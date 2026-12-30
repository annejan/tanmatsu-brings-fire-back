# SPDX-FileCopyrightText: 2026 Anne Jan Brouwer
# SPDX-License-Identifier: CC0-1.0
SRC = main.c $(filter-out ../src/music.c,$(wildcard ../src/*.c))
OBJ = $(patsubst %.c,obj/%.o,$(notdir $(SRC)))
VPATH = ../src:.
film: $(OBJ)
	$(CC) -g $(SAN) -o $@ $^ -lm -lpthread
obj/%.o: %.c $(wildcard ../src/*.h)
	@mkdir -p obj
	$(CC) -O2 -g $(SAN) -ffast-math -fno-finite-math-only -Wall -Wextra -Wno-misleading-indentation -c -o $@ $<
