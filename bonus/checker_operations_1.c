#include "push_swap.h"

int	checker_execute(int op, t_stack **a, t_stack **b)
{
	if (op == OP_SA)
		checker_swap(a);
	else if (op == OP_SB)
		checker_swap(b);
	else if (op == OP_SS)
		return (checker_swap(a), checker_swap(b), 1);
	else if (op == OP_PA)
		checker_push(b, a);
	else if (op == OP_PB)
		checker_push(a, b);
	else if (op == OP_RA)
		checker_rotate(a);
	else if (op == OP_RB)
		checker_rotate(b);
	else if (op == OP_RR)
		return (checker_rotate(a), checker_rotate(b), 1);
	else if (op == OP_RRA)
		checker_reverse_rotate(a);
	else if (op == OP_RRB)
		checker_reverse_rotate(b);
	else if (op == OP_RRR)
		return (checker_reverse_rotate(a),
			checker_reverse_rotate(b), 1);
	else
		return (0);
	return (1);
}
