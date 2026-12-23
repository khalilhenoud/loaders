/**
 * @file utils.h
 * @author khalilhenoud@gmail.com
 * @brief
 * @version 0.1
 * @date 2023-01-02
 *
 * @copyright Copyright (c) 2023
 *
 */
#ifndef LOADERS_UTILS_INCLUDED_H
#define LOADERS_UTILS_INCLUDED_H

#ifdef __cpluscplus
extern "C" {
#endif

#include <stdint.h>
#include <loaders/internal/module.h>


typedef struct allocator_t allocator_t;

LOADERS_API
const char *
read_file(
  const char *path,
  size_t* file_size);

#ifdef __cpluscplus
}
#endif
#endif