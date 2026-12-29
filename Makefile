# Projet : simulation d'un rond-point
#
#   make          compile le programme
#   make run      compile et lance la simulation
#   make tsan     compile et lance avec ThreadSanitizer (erreurs entre threads)
#   make valgrind lance avec Valgrind (fuites de mémoire)
#   make clean    supprime les fichiers compilés

CC     := gcc
CFLAGS := -std=c11 -D_POSIX_C_SOURCE=200809L -Wall -Wextra -g -O1 -pthread -MMD -MP
TSAN   := -fsanitize=thread

SRC      := $(wildcard src/*.c)
OBJ      := $(SRC:src/%.c=build/normal/%.o)
OBJ_TSAN := $(SRC:src/%.c=build/tsan/%.o)

.PHONY: all run tsan valgrind clean

all: rondpoint

rondpoint: $(OBJ)
	$(CC) -pthread $^ -o $@

rondpoint_tsan: $(OBJ_TSAN)
	$(CC) -pthread $(TSAN) $^ -o $@

build/normal/%.o: src/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

build/tsan/%.o: src/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) $(TSAN) -c $< -o $@

run: rondpoint
	./rondpoint

# setarch -R : sans lui, ThreadSanitizer peut refuser de démarrer sur un Ubuntu récent
tsan: rondpoint_tsan
	setarch -R ./rondpoint_tsan

valgrind: rondpoint
	valgrind --leak-check=full --error-exitcode=1 ./rondpoint

clean:
	rm -rf build rondpoint rondpoint_tsan

-include $(OBJ:.o=.d) $(OBJ_TSAN:.o=.d)
