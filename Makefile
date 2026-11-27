BUILD_DIR := build
OBJ_DIR := ${BUILD_DIR}/obj

TARGET := mechazilla
OBJS := main.o

CFLAGS := -Wall -Wextra -std=c17

all: build ${OBJS}
	${CC} ${CFLAGS} ${OBJ_DIR}/${OBJS} -o ${BUILD_DIR}/${TARGET}

build:
	mkdir -p ${BUILD_DIR}
	mkdir -p ${OBJ_DIR}

${OBJS}: %.o: %.c
	${CC} -c $^ -o ${OBJ_DIR}/$@

clean:
	rm ${OBJ_DIR}/*.o
