/* slot_state.h — trạng thái một ô đỗ, giao diện chung giữa các mô-đun.
 * slot_fsm, park_graph, rs485_protocol đều dùng kiểu này. Muốn đổi phải báo cả
 * nhóm, vì giá trị số đi thẳng vào khung truyền trên bus.
 */
#ifndef SLOT_STATE_H
#define SLOT_STATE_H

typedef enum {
    SLOT_FREE      = 0,   /* trống                                       */
    SLOT_RESERVED  = 1,   /* đã giữ chỗ, chưa có xe. Chỉ bộ trung tâm đặt */
    SLOT_OCCUPIED  = 2,   /* có xe, đỗ đúng                              */
    SLOT_MISPARKED = 3,   /* có xe, đỗ lệch                              */
    SLOT_OFFLINE   = 4    /* mất liên lạc. Chỉ bộ trung tâm đặt           */
} slot_state_t;

#endif
