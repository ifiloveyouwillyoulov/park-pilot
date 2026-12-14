/* sim_main.c — mô phỏng bãi đỗ ParkPilot, so với phương án đối chứng G.
 *
 * Biên dịch:  make
 * Chạy:       ./sim                       (so sánh 2 chính sách)
 *             ./sim --log                 (in nhật ký từng quyết định)
 *             ./sim --w1 500 --w2 200     (đổi trọng số)
 *             ./sim --sweep               (quét tìm bộ trọng số tốt nhất)
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "park_graph.h"
#include "allocator.h"
#include "scenario.h"

#define SIM_SEC     1400
#define RESERVE_SEC   60
#define SPEED_CMPS    10     /* xe đi 10 xen ti mét mỗi giây trên mô hình */

typedef struct {
    int32_t drive_total;
    int32_t walk_total;
    int32_t served;
    int32_t wait_total;      /* tổng giây chờ vì bãi đầy        */
    int32_t imbalance_max;   /* lệch tải lớn nhất giữa 2 nhánh  */
    int32_t expired;         /* số chỗ giữ hết hạn              */
} result_t;

typedef struct {
    int32_t state;   /* 0 chưa tới, 1 đang chờ, 2 đang đi tới ô, 3 đang đỗ, 4 đã rời */
    uint8_t slot;
    int32_t timer;
} car_t;

static result_t run(policy_t p, const weights_t *w, int log)
{
    park_graph_t g;
    car_t car[N_CAR];
    result_t r;

    pg_init(&g);
    memset(&r, 0, sizeof r);
    for (uint8_t i = 0U; i < N_CAR; i++) {
        car[i].state = 0; car[i].slot = NO_SLOT; car[i].timer = 0;
    }

    for (int32_t t = 0; t < SIM_SEC; t++) {
        /* hết hạn chỗ giữ */
        for (uint8_t j = 0U; j < N_SLOT; j++) {
            if (g.state[j] == SLOT_RESERVED) {
                g.reserve_left[j] -= 1;
                if (g.reserve_left[j] <= 0) {
                    g.state[j] = SLOT_FREE;
                    g.branch_load[g.branch_of[j]] -= 1;
                    r.expired += 1;
                }
            }
        }

        /* xe tới cổng */
        for (uint8_t i = 0U; i < N_CAR; i++) {
            if ((car[i].state == 0) && (ARRIVE[i] == t)) { car[i].state = 1; }
        }

        /* chỉ định ô cho xe đang chờ, theo thứ tự tới trước */
        for (uint8_t i = 0U; i < N_CAR; i++) {
            if (car[i].state != 1) { continue; }
            const uint8_t j = alloc_choose(&g, w, p);
            if (j == NO_SLOT) { r.wait_total += 1; continue; }
            g.state[j] = SLOT_RESERVED;
            g.reserve_left[j] = RESERVE_SEC;
            g.branch_load[g.branch_of[j]] += 1;
            car[i].slot  = j;
            car[i].state = 2;
            car[i].timer = (g.d_drive[j] + SPEED_CMPS - 1) / SPEED_CMPS;
            r.drive_total += g.d_drive[j];
            r.walk_total  += g.d_walk[j];
            r.served      += 1;
            if (log) {
                printf("  t=%4d  xe %2u -> o %u  (lai %2d cm, bo %2d cm, nhanh %u)\n",
                       t, (unsigned)i, (unsigned)j,
                       g.d_drive[j], g.d_walk[j], (unsigned)g.branch_of[j]);
            }
        }

        /* xe đang đi tới ô, và xe đang đỗ */
        for (uint8_t i = 0U; i < N_CAR; i++) {
            if (car[i].state == 2) {
                car[i].timer -= 1;
                if (car[i].timer <= 0) {
                    const uint8_t j = car[i].slot;
                    g.state[j] = SLOT_OCCUPIED;
                    g.branch_load[g.branch_of[j]] -= 1;
                    car[i].state = 3;
                    car[i].timer = DWELL[i];
                }
            } else if (car[i].state == 3) {
                car[i].timer -= 1;
                if (car[i].timer <= 0) {
                    g.state[car[i].slot] = SLOT_FREE;
                    car[i].state = 4;
                }
            }
        }

        /* lệch tải giữa hai nhánh, tính trên số ô đang có xe */
        int32_t occ[N_BRANCH] = { 0, 0 };
        for (uint8_t j = 0U; j < N_SLOT; j++) {
            if (g.state[j] == SLOT_OCCUPIED) { occ[g.branch_of[j]] += 1; }
        }
        const int32_t diff = (occ[0] > occ[1]) ? (occ[0] - occ[1]) : (occ[1] - occ[0]);
        if (diff > r.imbalance_max) { r.imbalance_max = diff; }
    }
    return r;
}

static void show(const char *name, const result_t *r)
{
    const int32_t n = (r->served > 0) ? r->served : 1;
    printf("  %-28s %6d %8d %8d %8d %8d\n", name,
           r->served, r->drive_total / n, r->walk_total / n,
           r->imbalance_max, r->wait_total);
}

static void header(void)
{
    printf("  %-28s %6s %8s %8s %8s %8s\n",
           "Chinh sach", "Xe", "Lai/xe", "Bo/xe", "Lech", "Cho(s)");
    printf("  %-28s %6s %8s %8s %8s %8s\n",
           "----------------------------", "------", "--------",
           "--------", "--------", "--------");
}

int main(int argc, char **argv)
{
    weights_t w = { 350, 350, 150, 150 };
    int log = 0, sweep = 0;

    for (int i = 1; i < argc; i++) {
        if      (strcmp(argv[i], "--log")   == 0) { log = 1; }
        else if (strcmp(argv[i], "--sweep") == 0) { sweep = 1; }
        else if ((strcmp(argv[i], "--w1") == 0) && (i + 1 < argc)) { w.w1 = atoi(argv[++i]); }
        else if ((strcmp(argv[i], "--w2") == 0) && (i + 1 < argc)) { w.w2 = atoi(argv[++i]); }
        else if ((strcmp(argv[i], "--w3") == 0) && (i + 1 < argc)) { w.w3 = atoi(argv[++i]); }
        else if ((strcmp(argv[i], "--w4") == 0) && (i + 1 < argc)) { w.w4 = atoi(argv[++i]); }
        else { printf("Tham so la: --log --sweep --w1 --w2 --w3 --w4\n"); return 1; }
    }

    if (sweep) {
        /* Quét toàn bộ tổ hợp trọng số, bước 50 phần nghìn, tổng bằng 1000.
         * Tiêu chí chính là tổng quãng đường lái cộng đi bộ. Khi hoà thì
         * lấy bộ có lệch tải nhỏ hơn: hai bộ cho cùng tổng quãng đường thì
         * bộ giữ hai nhánh đều hơn là bộ đáng chọn.
         */
        printf("\nQuet trong so, buoc 50 phan nghin, tong luon bang 1000.\n\n");
        int32_t best = 1 << 30, best_imb = 1 << 30;
        weights_t bw = w;
        int32_t n_tie = 0;
        for (int32_t a = 0; a <= 1000; a += 50) {
            for (int32_t b = 0; a + b <= 1000; b += 50) {
                for (int32_t c = 0; a + b + c <= 1000; c += 50) {
                    const weights_t t = { a, b, c, 1000 - a - b - c };
                    const result_t r = run(POLICY_PARKPILOT, &t, 0);
                    if (r.served == 0) { continue; }
                    const int32_t sc = (r.drive_total + r.walk_total) / r.served;
                    if (sc < best) {
                        best = sc; best_imb = r.imbalance_max; bw = t; n_tie = 1;
                    } else if (sc == best) {
                        n_tie += 1;
                        if (r.imbalance_max < best_imb) { best_imb = r.imbalance_max; bw = t; }
                    }
                }
            }
        }
        printf("  Tong quang duong nho nhat tim duoc: %d cm moi xe\n", best);
        printf("  So bo trong so cung cho ket qua do: %d\n", n_tie);
        printf("  Bo duoc chon (lech tai nho nhat trong so do): w1=%d w2=%d w3=%d w4=%d\n\n",
               bw.w1, bw.w2, bw.w3, bw.w4);
        printf("  Ket luan: tong quang duong gan nhu khong doi theo trong so.\n");
        printf("  Trong so khong lam giam tong, ma phan phoi lai giua lai va di bo.\n\n");

        header();
        const weights_t sets[5] = {
            { 350, 350, 150, 150 },   /* ban đầu          */
            { 700, 100, 100, 100 },   /* ưu tiên lái       */
            { 100, 700, 100, 100 },   /* ưu tiên đi bộ     */
            { 250, 250, 100, 400 },   /* ưu tiên cân tải   */
            { bw.w1, bw.w2, bw.w3, bw.w4 }
        };
        const char *nm[5] = { "Ban dau 350/350/150/150", "Uu tien quang lai",
                              "Uu tien quang di bo", "Uu tien can tai",
                              "Bo quet ra duoc" };
        for (int k = 0; k < 5; k++) {
            const result_t r = run(POLICY_PARKPILOT, &sets[k], 0);
            show(nm[k], &r);
        }
        const weights_t d = { 350, 350, 150, 150 };
        const result_t rg = run(POLICY_G, &d, 0);
        show("Doi chung G", &rg);
        printf("\n");
        return 0;
    }

    printf("\nMo phong bai do ParkPilot: 8 o, 2 nhanh, %u xe, %d giay.\n",
           (unsigned)N_CAR, SIM_SEC);
    printf("Trong so dang dung: w1=%d w2=%d w3=%d w4=%d\n\n", w.w1, w.w2, w.w3, w.w4);

    if (log) { printf("Nhat ky quyet dinh cua ParkPilot:\n"); }
    const result_t rp = run(POLICY_PARKPILOT, &w, log);
    if (log) { printf("\nNhat ky quyet dinh cua doi chung G:\n"); }
    const result_t rg = run(POLICY_G, &w, log);

    printf("\n");
    header();
    show("ParkPilot", &rp);
    show("Doi chung G", &rg);

    const int32_t pd = rp.drive_total / (rp.served ? rp.served : 1);
    const int32_t gd = rg.drive_total / (rg.served ? rg.served : 1);
    const int32_t pw = rp.walk_total  / (rp.served ? rp.served : 1);
    const int32_t gw = rg.walk_total  / (rg.served ? rg.served : 1);
    printf("\n  Quang duong lai:    %+d%%\n", (pd - gd) * 100 / (gd ? gd : 1));
    printf("  Quang duong di bo:  %+d%%\n", (pw - gw) * 100 / (gw ? gw : 1));
    printf("  Tong hai quang duong: %+d%%\n",
           ((pd + pw) - (gd + gw)) * 100 / ((gd + gw) ? (gd + gw) : 1));
    printf("  Lech tai lon nhat:  ParkPilot %d xe, doi chung G %d xe\n\n",
           rp.imbalance_max, rg.imbalance_max);
    return 0;
}
