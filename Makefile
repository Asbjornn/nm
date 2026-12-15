CC = cc
FLAGS = -g -Wall -Wextra -Wextra

NAME = ft_nm

FILES = main.c


all: ${NAME}

${NAME}:
	${CC} ${FLAGS} ${FILES} -o ${NAME}

clean:


fclean:
	@rm -rf ${NAME}

re:	fclean all

.PHONY: all clean fclean re
