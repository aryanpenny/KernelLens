#pragma once

void do_not_optimize(const void *p){

asm volatile("" : : "g"(p) : "memory");
}
