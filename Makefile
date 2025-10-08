# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: ergamboa <ergamboa@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/10/08 14:54:08 by ergamboa          #+#    #+#              #
#    Updated: 2025/10/08 14:56:12 by ergamboa         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

CC = cc
CFLAGS = -Wall -Wextra -Werror

NAME = get_next_line.a

B_SIZE ?= 42
C_BSIZE = -D BUFFER_SIZE=$(B_SIZE)

SRC = get_next_line.c get_next_line_utils.c
OBJ = $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	ar -rc $@ $^
	ranlib $@

%.o: %.c
	$(CC) $(CFLAGS) $(C_BSIZE) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

test: all
	$(CC) $(CFLAGS) $(C_BSIZE) main.c $(NAME) -o gnl_test

.PHONY: all clean fclean re test