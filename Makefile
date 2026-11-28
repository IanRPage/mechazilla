BUILD_DIR   := build
OBJ_DIR     := ${BUILD_DIR}/obj
TARGET      := ${BUILD_DIR}/mechazilla

SRC_DIR     := src
INCLUDE_DIR := include

SRCS        := ${shell find ${SRC_DIR} -name '*.c'}
OBJS        := ${patsubst ${SRC_DIR}/%.c,${OBJ_DIR}/%.o,${SRCS}}
DEPS        := ${patsubst ${OBJ_DIR}/%.o,${OBJ_DIR}/%.d,${OBJS}}

CFLAGS      := -I${INCLUDE_DIR} -Wall -Wextra -std=c17 -MMD -MP
LDFLAGS     := -ldl -lpthread -lm

all: ${TARGET}

${TARGET}: ${OBJS}
	@mkdir -p ${@D}
	${CC} ${LDFLAGS} $^ -o $@

${OBJ_DIR}/%.o: ${SRC_DIR}/%.c
	@mkdir -p ${@D}
	${CC} ${CFLAGS} -c $< -o $@

run: ${TARGET}
	@./${TARGET}

clean:
	rm -rf ${BUILD_DIR}/*

.PHONY: all run clean

-include ${DEPS}
