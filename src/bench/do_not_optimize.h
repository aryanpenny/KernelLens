#pragma once

inline void do_not_optimize(const void *p){

asm volatile("" : : "g"(p) : "memory");
}
