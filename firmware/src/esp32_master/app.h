/* app.h — dữ liệu gốc của bộ trung tâm và giao diện giữa các khối.
 * Bảng trạng thái 6 ô (g_park, 2 khu x 3 ô) là bản dữ liệu gốc, mọi khối chỉ đọc nó,
 * riêng bus và gate được ghi (báo cáo mục 5.2).
 */
#ifndef PP_APP_H
#define PP_APP_H

#include <Arduino.h>

extern "C" {
#include "allocator.h"
#include "bus_node.h"
#include "park_graph.h"
#include "rs485_protocol.h"
}

extern park_graph_t g_park;
extern master_t     g_master;

/* Lần chỉ định ô gần nhất, cho màn hình, mũi tên và MQTT. */
typedef struct {
    uint8_t  slot;        /* NO_SLOT nếu xe gần nhất bị từ chối vì hết chỗ */
    uint32_t at_ms;       /* 0 là chưa có xe nào */
    uint32_t cost_us;     /* thời gian tính hàm chi phí (Bảng 2.7: <= 10 ms) */
    uint32_t count;       /* tổng số xe đã vào */
} assign_t;
extern assign_t g_assign;

/* bus_master.cpp */
void     bus_begin(void);
void     bus_cycle(uint32_t now);      /* hỏi lần lượt 2 nút, gọi mỗi POLL_MS */
uint32_t bus_last_cycle_us(void);
uint32_t bus_max_cycle_us(void);

/* gate.cpp */
void gate_begin(void);
void gate_update(uint32_t now);
void gate_sim_car(uint8_t exit_gate); /* lệnh 'i' / 'o' trên cổng nối tiếp */
void gate_test(uint8_t exit_gate, uint32_t now); /* lệnh '1' / '2': mở thẳng servo để thử */
void gate_sweep_test(void);                     /* lệnh '3': quay hết dải 0°–180° */
void gate_bench_toggle(void);                   /* lệnh '6': IR mở thẳng servo, bỏ qua chọn ô */
bool gate_in_open(void);
bool gate_out_open(void);

/* display.cpp */
void display_begin(void);
void display_update(uint32_t now);
void display_test(void);                         /* lệnh '4': thử riêng OLED */
uint8_t zone_free(uint8_t zone);      /* số ô trống của khu, 0xFF nếu khu mất liên lạc */

/* guide.cpp */
void     guide_begin(void);
void     guide_update(uint32_t now);
uint16_t guide_last_mm(void);         /* 0 nếu chưa đo được */

/* telemetry.cpp */
void telemetry_begin(void);
void telemetry_update(uint32_t now);

#endif
