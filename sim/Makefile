CC     = gcc
CFLAGS = -Wall -Wextra -Werror -std=c99 -O2

CORE_SRCS = park_graph.c allocator.c rs485_protocol.c slot_fsm.c bus_node.c
CORE_HDRS = slot_state.h park_graph.h allocator.h rs485_protocol.h slot_fsm.h bus_node.h

all: sim test_all

sim: sim_main.c allocator.c park_graph.c allocator.h park_graph.h slot_state.h scenario.h
	$(CC) $(CFLAGS) sim_main.c allocator.c park_graph.c -o sim

test_all: test_all.c $(CORE_SRCS) $(CORE_HDRS)
	$(CC) $(CFLAGS) test_all.c $(CORE_SRCS) -o test_all

run: sim
	./sim

test: test_all
	./test_all

clean:
	rm -f sim test_all

.PHONY: all run test clean
