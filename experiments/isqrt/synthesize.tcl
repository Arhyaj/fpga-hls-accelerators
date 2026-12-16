# Run from this directory in a compatible Vitis HLS Tcl flow.
# Example target only; change the part to match your board.
foreach top {isqrt_iterative isqrt_unrolled} {
    open_project -reset hls_$top
    set_top $top
    add_files isqrt.cpp
    open_solution -reset solution1
    set_part {xc7z020clg484-1}
    create_clock -period 10 -name default
    csynth_design
    close_project
}
exit
