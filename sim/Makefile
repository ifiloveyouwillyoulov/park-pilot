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

demo: all
	@echo "=== [1/4] CHAY 28 CA KIEM THU DON VI & TICH HOP (MISRA-C) ==="
	./test_all
	@echo "=== [2/4] SO SANH PARKPILOT VS DOI CHUNG G (30 XE, MAC DINH) ==="
	./sim
	@echo "=== [3/4] THU DOI TRONG SO TRUC TIEP (UU TIEN QUANG LAI 700/100/100/100) ==="
	./sim --w1 700 --w2 100 --w3 100 --w4 100
	@echo "=== [4/4] QUET TOAN BO KHONG GIAN TRONG SO (--sweep) ==="
	./sim --sweep

clean:
	rm -f sim test_all

.PHONY: all run test demo clean
