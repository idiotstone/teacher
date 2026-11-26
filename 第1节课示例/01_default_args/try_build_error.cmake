# ============================================================
# 辅助脚本：故意编译一个"预期报错"的示例，把编译器的报错
# 原样打印出来，但让目标本身显示为成功（因为报错才是正确结果）。
#
# 用法（由 CMakeLists.txt 的 error_01/02/03 目标自动调用）：
#   cmake -DTRY_CC=<编译器> -DTRY_SRC=<源文件> -DTRY_OUT=<输出.o> -P try_build_error.cmake
# ============================================================
if(NOT DEFINED TRY_CC OR NOT DEFINED TRY_SRC OR NOT DEFINED TRY_OUT)
    message(FATAL_ERROR "用法: cmake -DTRY_CC=... -DTRY_SRC=... -DTRY_OUT=... -P try_build_error.cmake")
endif()

execute_process(
    COMMAND ${TRY_CC} -c ${TRY_SRC} -o ${TRY_OUT}
    RESULT_VARIABLE rc
    OUTPUT_VARIABLE stdout
    ERROR_VARIABLE  stderr
)

if(rc EQUAL 0)
    message(FATAL_ERROR "\n[意外] ${TRY_SRC} 竟然编译通过了 —— 这个示例本该报错！请检查编译器。")
else()
    message(STATUS "[符合预期] 编译器报错如下（这就是上课要给学生看的原文）：")
    message("${stderr}${stdout}")
endif()
