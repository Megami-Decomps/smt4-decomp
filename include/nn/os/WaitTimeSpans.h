/* The two waiting times an SDK header gives every file that includes it: each including file has its own copy,
 * constructed by its static initialiser. IV's image holds over 500 such initialisers (-1 and 0 stored as two
 * 8-byte objects); where a file addresses several of its globals from one pool word, these 16 bytes (and the
 * padding that aligns them) are part of the offsets. The names are ours. */
#ifndef NN_OS_WAITTIMESPANS_H
#define NN_OS_WAITTIMESPANS_H

#include "nn/fnd/TimeSpan.h"

static const nn::fnd::TimeSpan WAIT_TIME_INFINITE = nn::fnd::TimeSpan::FromNanoSeconds(-1);
static const nn::fnd::TimeSpan WAIT_TIME_ZERO;

#endif
