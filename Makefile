CC = cc
FLAGS = -g -Wall -Wextra -Werror

NAME = ft_nm

SRCS = src/main.c

OBJ    = ${SRCS:.c=.o}

all: ${NAME}

${NAME}: ${SRCS}
	mkdir -p src/object
	${CC} ${FLAGS} ${SRCS} -o ${NAME}

clean:
	rm -rf src/object


fclean: clean
	@rm -rf ${NAME}

re:	fclean all

container:
	docker build -t ftnm .
	docker run -it --rm -v "$$PWD":/work ftnm bash

.PHONY: all clean fclean re container
