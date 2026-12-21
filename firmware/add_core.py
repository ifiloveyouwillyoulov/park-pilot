# Thêm mã lõi MISRA-C trong ../sim vào bản build của mọi môi trường.
# Chỉ lấy 5 mô-đun lõi; sim_main.c, sim_demo.c, test_all.c là của máy tính.
Import("env")  # noqa: F821  (biến do PlatformIO cấp)

import os

CORE = ["park_graph.c", "allocator.c", "rs485_protocol.c", "slot_fsm.c", "bus_node.c"]

sim_dir = os.path.normpath(os.path.join(env.subst("$PROJECT_DIR"), "..", "sim"))  # noqa: F821
env.BuildSources(  # noqa: F821
    os.path.join("$BUILD_DIR", "core"),
    sim_dir,
    src_filter=["-<*>"] + ["+<%s>" % f for f in CORE],
)
