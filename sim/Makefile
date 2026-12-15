CC     = gcc
CFLAGS = -Wall -Wextra -Werror -std=c99 -O2

CORE_SRCS = park_graph.c allocator.c rs485_protocol.c slot_fsm.c bus_node.c
CORE_HDRS = slot_state.h park_graph.h allocator.h rs485_protocol.h slot_fsm.h bus_node.h

all: sim test_all

sim: sim_main.c sim_demo.c sim_modes.h scenario.h $(CORE_SRCS) $(CORE_HDRS)
	$(CC) $(CFLAGS) sim_main.c sim_demo.c $(CORE_SRCS) -o sim

test_all: test_all.c $(CORE_SRCS) $(CORE_HDRS)
	$(CC) $(CFLAGS) test_all.c $(CORE_SRCS) -o test_all

run: sim
	./sim

test: test_all
	./test_all

demo: all
	@echo "=== [1/6] CHAY 29 CA KIEM THU DON VI & TICH HOP (MISRA-C) ==="
	./test_all
	@echo "=== [2/6] TRINH DIEN BUS RS-485 & CRC-16 (--bus, Hy) ==="
	./sim --bus
	@echo "=== [3/6] TRINH DIEN LOC TRUNG VI & MAY TRANG THAI (--fsm, Lam) ==="
	./sim --fsm
	@echo "=== [4/6] SO SANH PARKPILOT VS DOI CHUNG G (30 XE, Minh) ==="
	./sim
	@echo "=== [5/6] KIEM CHUNG 1000 KICH BAN NGAU NHIEN (--random 1000) ==="
	./sim --random 1000
	@echo "=== [6/6] QUET TOAN BO 1771 BO TRONG SO (--sweep) ==="
	./sim --sweep

clean:
	rm -f sim test_all

.PHONY: all run test demo clean
