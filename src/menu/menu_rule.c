#include "menu.h"

/*
** Returns the i-th preset rule, i going from 0 to MENU_RULES - 1: Conway's
** Life, HighLife, Day & Night, Seeds, Replicator, Life without death, Morley
** and Diamoeba.
*/
const char  *menu_rule(int i)
{
	static const char   *rules[MENU_RULES] = {"B3/S23", "B36/S23",
		"B3678/S34678", "B2/S", "B1357/S1357", "B3/S012345678",
		"B368/S245", "B35678/S5678"};
	
		return (rules[i]);
}

/*
** Returns the name of the draft's rule: the name of the preset whose masks
** equal m's birth and survive (in the same order as menu_rule), or "Custom"
** if none does. The name follows the masks, so typing digits that happen to
** make a preset (B3 then 6 on Birth) shows that preset's name.
*/
const char  *menu_rule_name(const t_menu *m)
{
	static const char   *names[MENU_RULES] = {"Conway", "HighLife",
		"Day & Night", "Seeds", "Replicator", "No death", "Morley",
		"Diamoeba"};
	Uint16              b;
	Uint16              s;
	int                 i;

	i = -1;
	while (++i < MENU_RULES)
		if (parse_rule(menu_rule(i), &b, &s) == no_error
			&& b == m->birth && s == m->survive)
			return (names[i]);
	return ("Custom");
}

/*
** On the Birth or Survive row, switches the number n (0 to 8) on or off in
** the draft's mask: XOR flips bit n, so typing a number again removes it.
** The digits stay in order and can't repeat, and every result is a valid
** rule. Sets dirty so Enter rebuilds the world. Does nothing on other rows.
*/
void    menu_digit(int n)
{
	t_menu  *m;

	m = menu_self();
	if (m->row == ROW_BIRTH)
		m->birth ^= 1 << n;
	else if (m->row == ROW_SURVIVE)
		m->survive ^= 1 << n;
	else
		return ;
	m->dirty = true;
}

/*
** On the Birth or Survive row (Backspace), switches all its numbers off, so
** a new set can be typed from scratch. Sets dirty. Does nothing on other rows.
*/
void	menu_clear_digits(void)
{
	t_menu	*m;
	m = menu_self();
	if (m->row == ROW_BIRTH)
		m->birth = 0;
	else if (m->row == ROW_SURVIVE)
		m->survive = 0;
	else
		return ;
	m->dirty = true;
}
