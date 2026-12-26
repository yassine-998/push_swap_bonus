NAME = push_swap
BONUS_NAME = checker

CC = cc
CFLAGS = -Wall -Wextra -Werror -I.

SRCS = ft_atoi.c parsing.c check_range.c ft_split.c push_swap_utils.c \
swap.c push.c rotate.c reverse_rotate.c sort_simple.c sort_medium.c get_highest_rank.c \
bring_to_top.c bring_b_to_top.c push_swap_utils_1.c sort_complex.c main.c \
bench_mark.c parsing_utils.c sort.c benchmark_2.c operation.c

OBJS = $(SRCS:.c=.o)

BONUS_SRCS = bonus/checker.c bonus/checker_operations.c \
bonus/checker_operations_1.c bonus/checker_utils.c bonus/checker_read.c

BONUS_OBJS = $(BONUS_SRCS:.c=.o)

COMMON_OBJS = $(filter-out main.o,$(OBJS))

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

bonus: $(BONUS_NAME)

$(BONUS_NAME): $(COMMON_OBJS) $(BONUS_OBJS)
	$(CC) $(CFLAGS) $(COMMON_OBJS) $(BONUS_OBJS) -o $(BONUS_NAME)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(BONUS_OBJS)

fclean: clean
	rm -f $(NAME) $(BONUS_NAME)

re: fclean all

.PHONY: all bonus clean fclean re
