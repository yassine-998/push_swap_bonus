/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaelaaja <yaelaaja@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 10:06:06 by yaelaaja          #+#    #+#             */
/*   Updated: 2026/12/21 10:00:00 by yaelaaja         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdbool.h>
# include <stdlib.h>
# include <unistd.h>

# define INT_MAX_STR "2147483647"
# define INT_MIN_STR "-2147483648"

# define STRAT_ADAPTIVE 0
# define STRAT_SIMPLE 1
# define STRAT_MEDIUM 2
# define STRAT_COMPLEX 3

# define BENCH_SQRT "\xE2\x88\x9A"

# define OP_SA 0
# define OP_SB 1
# define OP_SS 2
# define OP_PA 3
# define OP_PB 4
# define OP_RA 5
# define OP_RB 6
# define OP_RR 7
# define OP_RRA 8
# define OP_RRB 9
# define OP_RRR 10
# define OP_COUNT 11

typedef struct s_bench
{
	long			count[OP_COUNT];
	long			mistakes;
	long			pairs;
}					t_bench;

typedef struct s_options
{
	int				strategy;
	int				strategy_set;
	int				bench;
}					t_options;

typedef struct s_stack
{
	int				value;
	int				rank;
	struct s_stack	*next;
}					t_stack;

void				free_split(char **s);
int					ft_strcmp(char *s1, char *s2);
int					parse_flag(char *arg, t_options *opt);
int					count_values(int ac, char **av, int start);
int					fill_values(int ac, char **av, int start, int *values);
int					check_duplicate(int *arry, int len);
int					parse_args(int ac, char **av, t_stack **stack_a,
						t_options *opt);
size_t				ft_strlen(const char *s);
int					is_number(char *str);
int					range_check(char *str);
char				**ft_split(char const *s, char c);
int					ft_atoi(const char *nptr);
char				*ft_substr(char const *s, unsigned int start, size_t len);
t_stack				*new_node(int value);
t_stack				*stack_init(int *arry, int len);
void				clean_list(t_stack **head);
void				indexing(t_stack *stack_a);
int					get_position(t_stack *stack, int index);
int					stack_size(t_stack *stack);
void				bring_to_top(t_stack **stack_a, int index, t_bench *bench);
void				bring_b_to_top(t_stack **stack_b, int pos, t_bench *bench);
int					get_chunk_size(int n);
int					highest_rank(t_stack *stack);
void				sort_simple(t_stack **stack_a, t_stack **stack_b,
						t_bench *bench);
void				sort_medium(t_stack **stack_a, t_stack **stack_b,
						t_bench *bench);
void				sort_complex(t_stack **stack_a, t_stack **stack_b,
						t_bench *bench);
void				run_sort(t_stack **a, t_stack **b, int strategy,
						t_bench *bench);
int					get_strategy(t_options *opt, t_bench *bench);
int					max_bits(int rank);
void				bench_add(t_bench *bench, int op);
void				write_operation(t_bench *bench, int op, char *str, int len);
void				bench_disorder(t_stack *stack, t_bench *bench);
void				print_strategy(int requested, int used);
void				bench_putstr(char *str);
void				print_counts(t_bench *b);
void				bench_putnbr(long n);
void				bench_putpercent(long mistakes, long pairs);
void				bench_label(char *name);
void				bench_count(char *name, long value, int last);
void				print_class(int used);
void				bench_report(t_bench *bench, int requested, int used);
void				sort_two(t_stack **stack_a, t_bench *bench);
void				sort_three(t_stack **stack_a, t_bench *bench);
void				sort_five(t_stack **stack_a, t_stack **stack_b,
						t_bench *bench);
void				sa(t_stack **stack_a, t_bench *bench);
void				sb(t_stack **stack_b, t_bench *bench);
void				ss(t_stack **stack_a, t_stack **stack_b, t_bench *bench);
void				pb(t_stack **stack_a, t_stack **stack_b, t_bench *bench);
void				pa(t_stack **stack_a, t_stack **stack_b, t_bench *bench);
void				ra(t_stack **stack_a, t_bench *bench);
void				rb(t_stack **stack_b, t_bench *bench);
void				rr(t_stack **stack_a, t_stack **stack_b, t_bench *bench);
void				rra(t_stack **stack_a, t_bench *bench);
void				rrb(t_stack **stack_b, t_bench *bench);
void				rrr(t_stack **stack_a, t_stack **stack_b, t_bench *bench);
int		checker_read(t_stack **a, t_stack **b);
int		checker_sorted(t_stack *a);
int		checker_execute(int op, t_stack **a, t_stack **b);
void	checker_swap(t_stack **stack);
void	checker_push(t_stack **src, t_stack **dst);
void	checker_rotate(t_stack **stack);
void	checker_reverse_rotate(t_stack **stack);

#endif
