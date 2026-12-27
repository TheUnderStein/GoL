<div align="center">

# 🧱 Arena Allocator

**Group allocations by lifetime, free each group in one call.**

![C](https://img.shields.io/badge/language-C-00599C?logo=c&logoColor=white)
![Compilers](https://img.shields.io/badge/compiler-GCC%20%7C%20Clang-informational)
![Threads](https://img.shields.io/badge/threads-single-lightgrey)

</div>

---

## 📖 Contents

- [Overview](#-overview)
- [Quick start](#-quick-start)
- [API](#-api)
- [Arenas](#-arenas)
- [How it works](#%EF%B8%8F-how-it-works)
- [Rules](#-rules)
- [Limitations](#%EF%B8%8F-limitations)

---

## ✨ Overview

With `malloc`, every allocation needs its own `free`, written in the right
place. Forget one and you leak; call one twice and you crash.

This allocator works differently. Each allocation goes into an **arena**, a
group of allocations that are freed together. You decide which arena from how
long the data lives:

| | `malloc` / `free` | Arena allocator |
|---|---|---|
| Freeing 30 temporary strings | 30 `free` calls | 1 line (`ARENA_SCOPE;`) |
| Early `return` on error | free everything allocated so far by hand | handled by the compiler |
| Forgotten `free` / double `free` | possible | can't happen |
| Cost of one allocation | `malloc` bookkeeping | a pointer bump |
| Use after free | possible | **still possible**, see [Rules](#-rules) |

---

## 🚀 Quick start

```c
#include "arena.h"

void	parse(const char *line)
{
	ARENA_SCOPE;                            // released when parse() exits
	char	*tok = arena_alloc(ARENA_TEMP, 64);
	/* ... */
}

int	main(void)
{
	char	*name = arena_alloc(ARENA_PERM, 32);  // lives until arena_cleanup()

	parse("hello world");
	arena_cleanup();                        // frees every arena
	return (0);
}
```

Compile the two source files with your project:

```sh
cc -Wall -Wextra -Werror arena_alloc.c arena_cleanup.c main.c -o prog
```

### 📁 Files

| File | Role |
|---|---|
| `arena.h` | Public API: the only header your code includes. |
| `arena_internal.h` | Private types and `arena_head`: included only by `arena_*.c`. |
| `arena_alloc.c` | `arena_alloc`, `arena_mark`, `arena_release`. |
| `arena_cleanup.c` | `arena_clear`, `arena_cleanup`. |

---

## 🧰 API

| Function | Description |
|---|---|
| `void *arena_alloc(t_arena id, size_t size)` | Returns `size` bytes of **zeroed, 16-byte aligned** memory from arena `id`, or `NULL` on failure. |
| `void arena_clear(t_arena id)` | Frees everything in arena `id`. |
| `void arena_cleanup(void)` | Frees every arena. Call it before exiting. |
| `ARENA_SCOPE;` | Put at the start of a block: `ARENA_TEMP` is rolled back to its current state when the block exits, whatever the exit path. |
| `t_arena_mark arena_mark(void)` | Manual form of `ARENA_SCOPE`: saves the state of `ARENA_TEMP`. |
| `void arena_release(t_arena_mark *m)` | Restores `ARENA_TEMP` to the state saved in `m`. |

### ⚙️ Settings (`arena.h`)

| Macro | Value | Meaning |
|---|---|---|
| `ARENA_ALIGN` | `16` | Alignment of every allocation; sizes are rounded up to it. |
| `ARENA_BLOCK_SIZE` | `65536` (64 KB) | Size of a shared block. Allocations over `ARENA_BLOCK_SIZE / 4` (16 KB) get their own block. Keep it a multiple of 4096. |

---

## 🗂 Arenas

Arenas are listed in `t_arena`, in `arena.h`:

| Arena | For | Freed by |
|---|---|---|
| `ARENA_PERM` | data that lives for the whole program | `arena_cleanup()` |
| `ARENA_TEMP` | short-lived data | `ARENA_SCOPE`, or `arena_clear(ARENA_TEMP)` at the end of each main-loop iteration |

> [!NOTE]
> Both arenas run exactly the same code. What makes `ARENA_TEMP` "temporary" is
> only that you free it often.

### ➕ Adding an arena

Add a value before `ARENA_COUNT`. Nothing else changes, since every function
loops up to it. For example, a clipboard that lives from one copy to the next:

```c
typedef enum e_arena {
	ARENA_PERM,
	ARENA_TEMP,
	ARENA_CLIPBOARD,
	ARENA_COUNT
}	t_arena;

void	copy(const char *text, size_t len)
{
	arena_clear(ARENA_CLIPBOARD);                    // drop the old clipboard
	g_clip = arena_alloc(ARENA_CLIPBOARD, len + 1);
	memcpy(g_clip, text, len);                 // copy the data in
}
```

---

## ⚙️ How it works

### 🧩 Blocks

Each arena holds two linked lists of blocks, newest first:

```
ARENA_TEMP
 ├─ small:  [64 KB, 70% used] → [64 KB, full] → NULL
 └─ big:    [20 KB] → [1 MB] → NULL
```

- **small list**: shared blocks of `ARENA_BLOCK_SIZE` bytes.
- **big list**: one block per allocation over `ARENA_BLOCK_SIZE / 4`, sized exactly
  to it.

`arena_alloc` rounds `size` up to a multiple of `ARENA_ALIGN`, then:

1. **Big** (over 16 KB): creates a block of exactly that size in the big list.
2. **Small**: takes the space from the end of the newest small block
   (`used += size`). If it doesn't fit, a new small block is created.

Older small blocks are never reused, so the space left at the end of a full
block is lost until the arena is cleared. A small allocation is at most
16 KB, so a block wastes less than that, and usually only a few bytes.

### 🔖 Scopes

`arena_mark` takes a **bookmark** of `ARENA_TEMP`: the head of each list, and the
`used` of the newest small block. `arena_release` goes back to it:

1. Frees every block created since the mark, in both lists.
2. Zeroes the part of the marked block used since the mark, so later
   allocations still get zeroed memory.
3. Restores its `used`.

```
mark      [####........]   used = 4
inside    [####XXXXX...]   used = 9
release   [####........]   used = 4: the X's are zeroed and reusable
```

`ARENA_SCOPE` declares a local `t_arena_mark` with
`__attribute__((cleanup(arena_release)))`, so the compiler calls `arena_release`
at **every** exit of the block. As if you had written:

```c
void	parse(char *line)
{
	t_arena_mark	arena_scope_mark_ = arena_mark();

	if (error)
	{
		arena_release(&arena_scope_mark_);    // inserted by the compiler
		return ;
	}
	arena_release(&arena_scope_mark_);        // inserted by the compiler
}
```

Each call has its own mark on its own stack frame, so scopes nest and
recursion works.

---

## 📏 Rules

> [!WARNING]
> **Never use a `ARENA_TEMP` pointer after its scope ends.** In particular, never
> return one from a function that uses `ARENA_SCOPE`.

```c
// ❌ s is released when the function returns: dangling pointer
char	*make_greeting(char *name)
{
	ARENA_SCOPE;
	char	*s = arena_alloc(ARENA_TEMP, 64);

	snprintf(s, 64, "hello %s", name);
	return (s);
}

// ✅ the caller owns the buffer
void	make_greeting(char *dst, size_t len, char *name)
{
	snprintf(dst, len, "hello %s", name);
}

void	caller(void)
{
	ARENA_SCOPE;
	char	*g = arena_alloc(ARENA_TEMP, 64);

	make_greeting(g, 64, "bob");
	puts(g);                     // fine until caller() returns
}
```

Other ways to fix it: leave `ARENA_SCOPE` out of the function so the memory belongs
to the caller's scope, or allocate in `ARENA_PERM`.

- 🔗 **Never store a pointer to a shorter-lived arena inside a longer-lived
  one**, for example a `ARENA_TEMP` string inside a `ARENA_PERM` struct. Copy the
  data instead.
- 🚫 **Never `free()` or `realloc()` a pointer from `arena_alloc`.**
- 📦 **Memory from other libraries isn't tracked.** Free what `readline`,
  `strdup`, etc. return yourself, or copy it into an arena and free the
  original.

---

## ⚠️ Limitations

| | Limitation | Why / what to do |
|---|---|---|
| 🧠 | **Not a garbage collector** | Nothing detects unused memory: you decide when an arena or scope is freed. |
| ✂️ | **No freeing of single allocations** | A long-lived allocation can't be freed alone: give it its own arena. |
| 🎯 | **Scopes only work on `ARENA_TEMP`** | `arena_mark` and `arena_release` are hardcoded to it. |
| 💥 | **Don't clear `ARENA_TEMP` inside an active `ARENA_SCOPE`** | `arena_clear(ARENA_TEMP)` or `arena_cleanup()` frees the marked blocks. If `malloc` reuses one of their addresses, the release stops at the wrong block. |
| 1️⃣ | **One `ARENA_SCOPE` per block** | Two in the same block declare the same variable: nest the second in `{ }`. |
| 🛠 | **GCC / Clang only for `ARENA_SCOPE`** | `__attribute__((cleanup))` is an extension. Elsewhere (MSVC), call `arena_mark`/`arena_release` by hand. |
| 🧵 | **Not thread-safe** | Arenas are global, with no locking: use from one thread only. |
| 🐢 | **Big allocations cost like `malloc`** | Each block is one `malloc` (node) and one `calloc` (zeroed data). |
