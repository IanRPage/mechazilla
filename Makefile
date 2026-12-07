ifeq "${filter debug,${MAKECMDGOALS}}" "debug"
ifneq "${filter install,${MAKECMDGOALS}}" ""
    ${error cannot combine debug and install}
endif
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

install: release
	install -Dm755 ${TARGET} "${HOME}/.local/bin/mechazilla"
	install -Dm644 daemon/mechazilla.service "${HOME}/.config/systemd/user/mechazilla.service"
	systemctl --user daemon-reload
	systemctl --user enable mechazilla.service
	systemctl --user restart mechazilla.service

uninstall:
	-systemctl --user disable --now mechazilla.service
	rm -f "${HOME}/.local/bin/mechazilla"
	rm -f "${HOME}/.config/systemd/user/mechazilla.service"
	systemctl --user daemon-reload

.PHONY: release debug run clean install uninstall

-include ${DEPS}
