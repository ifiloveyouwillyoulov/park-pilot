/* sim_main.c — mô phỏng bãi đỗ ParkPilot, so với phương án đối chứng G.
 *
 * Biên dịch:  make
 * Chạy:       ./sim                       (so sánh 2 chính sách)
 *             ./sim --log                 (in nhật ký từng quyết định)
 *             ./sim --w1 500 --w2 200     (đổi trọng số)
 *             ./sim --sweep               (quét toàn bộ tổ hợp trọng số)
 *             ./sim --peak                (kịch bản giờ cao điểm, xe tới dồn)
 *             ./sim --random 1000         (1000 kịch bản ngẫu nhiên)
 *             ./sim --bus | --fsm         (xem sim_demo.c)
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "park_graph.h"
#include "allocator.h"
#include "scenario.h"
#include "sim_modes.h"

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
    int32_t jam_max;         /* số xe đang trên đường lớn nhất trong một nhánh */
} result_t;

/* Kịch bản đang chạy. Mặc định là kịch bản cố định trong scenario.h. */
static const int32_t *g_arrive = ARRIVE;
static const int32_t *g_dwell  = DWELL;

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
        r.expired += pg_tick(&g);

        /* xe tới cổng */
        for (uint8_t i = 0U; i < N_CAR; i++) {
            if ((car[i].state == 0) && (g_arrive[i] == t)) { car[i].state = 1; }
        }

        /* chỉ định ô cho xe đang chờ, theo thứ tự tới trước */
        for (uint8_t i = 0U; i < N_CAR; i++) {
            if (car[i].state != 1) { continue; }
            const uint8_t j = alloc_choose(&g, w, p);
            if (j == NO_SLOT) { r.wait_total += 1; continue; }
            pg_reserve(&g, j, RESERVE_SEC);
            if (g.branch_load[g.branch_of[j]] > r.jam_max) {
                r.jam_max = g.branch_load[g.branch_of[j]];
            }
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
                    pg_drop_reservation(&g, j);
                    g.state[j] = SLOT_OCCUPIED;
                    car[i].state = 3;
                    car[i].timer = g_dwell[i];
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

/* In một số trung bình với 1 chữ số thập phân, chỉ dùng số nguyên. */
static void put_avg(int32_t total, int32_t n, int width)
{
    const int32_t x10 = (n > 0) ? (((total * 10) + (n / 2)) / n) : 0;
    char buf[16];
    snprintf(buf, sizeof buf, "%d.%d", (int)(x10 / 10), (int)(x10 % 10));
    printf(" %*s", width, buf);
}

/* Phần trăm thay đổi của a so với b, 1 chữ số thập phân, tính trên tổng. */
static void put_pct(const char *label, int32_t a, int32_t b)
{
    /* phần nghìn, làm tròn nửa xa số 0 */
    int32_t p10 = 0;
    if (b != 0) {
        const int32_t num = (a - b) * 1000;
        p10 = (num >= 0) ? ((num + (b / 2)) / b) : ((num - (b / 2)) / b);
    }
    const char sign = (p10 < 0) ? '-' : '+';
    if (p10 < 0) { p10 = -p10; }
    printf("  %-22s %c%d.%d%%\n", label, sign, (int)(p10 / 10), (int)(p10 % 10));
}

static void show(const char *name, const result_t *r)
{
    printf("  %-26s %4d", name, r->served);
    put_avg(r->drive_total, r->served, 7);
    put_avg(r->walk_total,  r->served, 7);
    put_avg(r->drive_total + r->walk_total, r->served, 7);
    printf(" %6d %6d %6d\n", r->imbalance_max, r->jam_max, r->wait_total);
}

static void header(void)
{
    printf("  %-26s %4s %7s %7s %7s %6s %6s %6s\n",
           "Chinh sach", "Xe", "Lai/xe", "Bo/xe", "Tong", "Lech", "Don", "Cho(s)");
    printf("  %-26s %4s %7s %7s %7s %6s %6s %6s\n",
           "--------------------------", "----", "-------", "-------",
           "-------", "------", "------", "------");
}

static void legend(void)
{
    printf("\n  Lai/xe, Bo/xe, Tong: xen ti met trung binh moi xe.\n");
    printf("  Lech: chenh lech so o co xe giua 2 nhanh, lon nhat trong ca phien.\n");
    printf("  Don: so xe cung luc dang tren duong vao mot nhanh, lon nhat. Day la\n");
    printf("       dai luong L ma trong so w4 tac dong vao.\n");
}

/* --sweep: quét toàn bộ tổ hợp trọng số, bước 50 phần nghìn, tổng bằng 1000.
 * So sánh trên tổng quãng đường cả phiên, không so trên số trung bình đã làm
 * tròn. So trên số làm tròn thì nhiều bộ khác nhau trông như hoà.
 */
static int do_sweep(int csv)
{
    const weights_t d = { 350, 350, 150, 150 };
    const result_t rg = run(POLICY_G, &d, 0);
    const result_t rd = run(POLICY_PARKPILOT, &d, 0);
    const int32_t g_sum = rg.drive_total + rg.walk_total;
    const int32_t d_sum = rd.drive_total + rd.walk_total;

    int32_t n_set = 0, n_best = 0, n_beat_g = 0, n_le_default = 0;
    int32_t best = 1 << 30, worst = 0;
    weights_t bw = d, ww = d;

    if (csv) { printf("w1,w2,w3,w4,drive_total,walk_total,served,imbalance_max,jam_max\n"); }
    for (int32_t a = 0; a <= 1000; a += 50) {
        for (int32_t b = 0; a + b <= 1000; b += 50) {
            for (int32_t c = 0; a + b + c <= 1000; c += 50) {
                const weights_t t = { a, b, c, 1000 - a - b - c };
                const result_t r = run(POLICY_PARKPILOT, &t, 0);
                const int32_t sum = r.drive_total + r.walk_total;
                if (csv) {
                    printf("%d,%d,%d,%d,%d,%d,%d,%d,%d\n", t.w1, t.w2, t.w3, t.w4,
                           r.drive_total, r.walk_total, r.served, r.imbalance_max, r.jam_max);
                }
                n_set += 1;
                if (sum < g_sum)  { n_beat_g += 1; }
                if (sum <= d_sum) { n_le_default += 1; }
                if (sum < best)       { best = sum; n_best = 1; bw = t; }
                else if (sum == best) { n_best += 1; }
                if (sum > worst)      { worst = sum; ww = t; }
            }
        }
    }
    if (csv) { return 0; }

    printf("\nQuet trong so: %d bo, buoc 50 phan nghin, tong luon bang 1000.\n", n_set);
    printf("Tieu chi: tong quang duong lai cong di bo cua ca phien %u xe.\n\n", (unsigned)N_CAR);
    printf("  Doi chung G                 %5d cm\n", g_sum);
    printf("  Bo mac dinh 350/350/150/150 %5d cm\n", d_sum);
    printf("  Bo tot nhat                 %5d cm  (vd w1=%d w2=%d w3=%d w4=%d, %d bo dat muc nay)\n",
           best, bw.w1, bw.w2, bw.w3, bw.w4, n_best);
    printf("  Bo te nhat                  %5d cm  (vd w1=%d w2=%d w3=%d w4=%d)\n\n",
           worst, ww.w1, ww.w2, ww.w3, ww.w4);
    printf("  So bo thang doi chung G:    %d tren %d\n", n_beat_g, n_set);
    printf("  So bo bang hoac hon mac dinh: %d tren %d\n\n", n_le_default, n_set);
    put_pct("Bo te nhat so voi G:", worst, g_sum);
    put_pct("Bo tot nhat so voi G:", best, g_sum);
    put_pct("Mac dinh so voi tot nhat:", d_sum, best);
    printf("\n");

    header();
    const weights_t sets[5] = {
        { 350, 350, 150, 150 }, { 700, 100, 100, 100 }, { 100, 700, 100, 100 },
        { 250, 250, 100, 400 }, bw
    };
    const char *nm[5] = { "Mac dinh 350/350/150/150", "Uu tien quang lai",
                          "Uu tien quang di bo", "Uu tien can tai", "Bo tot nhat" };
    for (int k = 0; k < 5; k++) {
        const result_t r = run(POLICY_PARKPILOT, &sets[k], 0);
        show(nm[k], &r);
    }
    show("Doi chung G", &rg);
    legend();
    printf("\n");
    return 0;
}

/* --random N: chạy N kịch bản sinh ngẫu nhiên, cùng nhịp tới và thời gian đỗ
 * với kịch bản cố định, để trả lời câu hỏi "kết quả có phải do chọn kịch bản".
 */
static int do_random(const weights_t *w, int32_t n_run)
{
    static int32_t arr[N_CAR], dw[N_CAR];
    int32_t win = 0, tie = 0, lose = 0, best_p = 1 << 30, worst_p = -(1 << 30);
    int64_t sum_pp = 0, sum_g = 0;

    for (int32_t k = 1; k <= n_run; k++) {
        uint32_t seed = (uint32_t)k * 2654435761U;
        int32_t t = 0;
        for (uint8_t i = 0U; i < N_CAR; i++) {
            arr[i] = t;
            t += 25 + (int32_t)(rng_next(&seed) % 21U);     /* 25 đến 45 giây */
            dw[i] = 120 + (int32_t)(rng_next(&seed) % 171U); /* 120 đến 290 giây */
        }
        g_arrive = arr; g_dwell = dw;
        const result_t a = run(POLICY_PARKPILOT, w, 0);
        const result_t b = run(POLICY_G, w, 0);
        const int32_t sa = a.drive_total + a.walk_total;
        const int32_t sb = b.drive_total + b.walk_total;
        sum_pp += sa; sum_g += sb;
        if (sa < sb) { win += 1; } else if (sa == sb) { tie += 1; } else { lose += 1; }
        const int32_t p = ((sa - sb) * 1000) / sb;
        if (p < best_p)  { best_p = p; }
        if (p > worst_p) { worst_p = p; }
    }
    g_arrive = ARRIVE; g_dwell = DWELL;

    printf("\n%d kich ban ngau nhien, moi kich ban %u xe, xe toi cach nhau 25 den 45 giay,\n",
           n_run, (unsigned)N_CAR);
    printf("do 120 den 290 giay. Trong so w1=%d w2=%d w3=%d w4=%d.\n\n", w->w1, w->w2, w->w3, w->w4);
    printf("  ParkPilot thang %d, hoa %d, thua %d.\n", win, tie, lose);
    printf("  Muc thay doi tong quang duong so voi G, tung kich ban:\n");
    printf("    tot nhat %d.%d%%, te nhat %+d.%d%%\n",
           (int)(best_p / 10), (int)((best_p < 0 ? -best_p : best_p) % 10),
           (int)(worst_p / 10), (int)((worst_p < 0 ? -worst_p : worst_p) % 10));
    put_pct("Cong don ca N kich ban:", (int32_t)(sum_pp / n_run), (int32_t)(sum_g / n_run));
    printf("\n");
    return 0;
}

int main(int argc, char **argv)
{
    weights_t w = { 350, 350, 150, 150 };
    int log = 0, sweep = 0, csv = 0, peak = 0, mode = 0;
    int32_t n_random = 0, noise = 20;

    for (int i = 1; i < argc; i++) {
        const int more = (i + 1 < argc);
        if      (strcmp(argv[i], "--log")   == 0) { log = 1; }
        else if (strcmp(argv[i], "--sweep") == 0) { sweep = 1; }
        else if (strcmp(argv[i], "--csv")   == 0) { csv = 1; }
        else if (strcmp(argv[i], "--peak")  == 0) { peak = 1; }
        else if (strcmp(argv[i], "--bus")   == 0) { mode = 1; }
        else if (strcmp(argv[i], "--fsm")   == 0) { mode = 2; }
        else if ((strcmp(argv[i], "--random") == 0) && more) { n_random = atoi(argv[++i]); }
        else if ((strcmp(argv[i], "--noise")  == 0) && more) { noise = atoi(argv[++i]); }
        else if ((strcmp(argv[i], "--w1") == 0) && more) { w.w1 = atoi(argv[++i]); }
        else if ((strcmp(argv[i], "--w2") == 0) && more) { w.w2 = atoi(argv[++i]); }
        else if ((strcmp(argv[i], "--w3") == 0) && more) { w.w3 = atoi(argv[++i]); }
        else if ((strcmp(argv[i], "--w4") == 0) && more) { w.w4 = atoi(argv[++i]); }
        else {
            printf("Tham so:\n"
                   "  (khong co)          so sanh ParkPilot voi doi chung G\n"
                   "  --log               in nhat ky tung quyet dinh\n"
                   "  --w1 .. --w4 N      doi trong so, tong nen bang 1000\n"
                   "  --peak              kich ban gio cao diem, xe toi don\n"
                   "  --sweep [--csv]     quet toan bo to hop trong so\n"
                   "  --random N          chay N kich ban ngau nhien\n"
                   "  --bus               khung truyen RS-485 va CRC-16\n"
                   "  --fsm [--noise P]   bo loc trung vi va may trang thai o,\n"
                   "                      P la nhieu phan nghin moi mau (mac dinh 20)\n");
            return 1;
        }
    }
    if ((w.w1 + w.w2 + w.w3 + w.w4) != 1000) {
        printf("Canh bao: tong trong so la %d, khong phai 1000.\n", w.w1 + w.w2 + w.w3 + w.w4);
    }

    if (mode == 1) { return demo_bus(); }
    if (mode == 2) { return demo_fsm(noise); }
    if (peak)      { g_arrive = ARRIVE_PEAK; }
    if (sweep)     { return do_sweep(csv); }
    if (n_random > 0) { return do_random(&w, n_random); }

    printf("\nMo phong bai do ParkPilot: %u o, %u nhanh, %u xe, %d giay, kich ban %s.\n",
           (unsigned)N_SLOT, (unsigned)N_BRANCH, (unsigned)N_CAR, SIM_SEC,
           peak ? "gio cao diem" : "co dinh");
    printf("Trong so dang dung: w1=%d w2=%d w3=%d w4=%d\n\n", w.w1, w.w2, w.w3, w.w4);

    if (log) { printf("Nhat ky quyet dinh cua ParkPilot:\n"); }
    const result_t rp = run(POLICY_PARKPILOT, &w, log);
    if (log) { printf("\nNhat ky quyet dinh cua doi chung G:\n"); }
    const result_t rg = run(POLICY_G, &w, log);

    printf("\n");
    header();
    show("ParkPilot", &rp);
    show("Doi chung G", &rg);
    printf("\n");
    put_pct("Quang duong lai:", rp.drive_total, rg.drive_total);
    put_pct("Quang duong di bo:", rp.walk_total, rg.walk_total);
    put_pct("Tong hai quang duong:", rp.drive_total + rp.walk_total,
            rg.drive_total + rg.walk_total);
    legend();
    printf("\n");
    return 0;
}
