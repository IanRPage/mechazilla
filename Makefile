ifeq "${filter debug,${MAKECMDGOALS}}" "debug"
	BUILD_DIR    := build/debug
	EXTRA_CFLAGS := -g -O0 -DDEBUG
else
	BUILD_DIR    := build/release
	EXTRA_CFLAGS := -O2
endif

OBJ_DIR     := ${BUILD_DIR}/obj
TARGET      := ${BUILD_DIR}/mechazilla

SRC_DIR     := src
INCLUDE_DIR := include

SRCS        := ${shell find ${SRC_DIR} -name '*.c'}
OBJS        := ${patsubst ${SRC_DIR}/%.c,${OBJ_DIR}/%.o,${SRCS}}
DEPS        := ${patsubst ${OBJ_DIR}/%.o,${OBJ_DIR}/%.d,${OBJS}}

CFLAGS      := -I${INCLUDE_DIR} -Wall -Wextra -std=c17 -MMD -MP ${EXTRA_CFLAGS}
LDLIBS      := -ldl -lpthread -lm

release: ${TARGET}

debug: ${TARGET}

${TARGET}: ${OBJS}
	@mkdir -p ${@D}
	${CC} $^ -o $@ ${LDLIBS}

${OBJ_DIR}/%.o: ${SRC_DIR}/%.c
	@mkdir -p ${@D}
	${CC} ${CFLAGS} -c $< -o $@

run: ${TARGET}
	@./${TARGET}

clean:
	rm -rf build/*

.PHONY: release debug run clean

-include ${DEPS}
