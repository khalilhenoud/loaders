/**
 * @file loader_wad2.h
 * @author khalilhenoud@gmail.com
 * @brief purpose is to extract texture_asset_t without external tools
 * @version 0.1
 * @date 2026-12-20
 *
 * @copyright Copyright (c) 2026
 *
 */
#ifndef LOADERS_LOADER_WAD2_H
#define LOADERS_LOADER_WAD2_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <loaders/internal/module.h>
#include <library/containers/cvector.h>


typedef
struct wad2_color_t {
  char r;
  char g;
  char b;
} wad2_color_t;

typedef wad2_color_t wad2_palette_t[256];

typedef
struct wad2_pic_t {
  int32_t width;
  int32_t height;
  uint8_t *pixels;          // not using FAM since I compact preload everything
} wad2_pic_t;

typedef
struct wad2_flat_t {
  int32_t size;
  uint8_t *data;
} wad2_flat_t;

typedef
struct wad2_miptext_raw_t {
  char name[16];
  int32_t width;           // multiple of 16
  int32_t height;          // multiple of 16
  uint32_t offsets[4];     // offsets from begining of struct
} wad2_miptext_raw_t;

typedef
struct wad2_miptext_t {
  char name[16];
  int32_t width;           // multiple of 16
  int32_t height;          // multiple of 16
  uint8_t *pixels[4];      // 4 lods max, keep dividing by 2 on each axis
} wad2_miptext_t;

// converted texture from miptext_t, the name will contain the pre and post
// appended names, pre: [* -> star_], [+ -> plus_], [- -> minu_], [/ -> divd_],
// post: _fbr appended if texture has pixel index in range [224-255]
typedef
struct wad2_ctexture_t {
  char name[32];
  int32_t width;
  int32_t height;
  cvector_t pixels;
} wad2_ctexture_t;

typedef
struct loader_wad2_header_t {
  uint8_t id[4];
  int32_t entry_count;
  int32_t offset;
} loader_wad2_header_t;

typedef
struct loader_wad2_entry_t {
  int32_t offset;         // offset in the wad
  int32_t dsize;          // size in the wad
  int32_t size;           // size at runtime
  uint8_t type;
  uint8_t cmprs;          // compression. 0 if none.
  int16_t dummy;          // padding
  char name[16];          // 1 to 16 chars, '\0' padded
} loader_wad2_entry_t;

typedef
struct loader_wad2_data_t {
  loader_wad2_header_t header;
  cvector_t entries;      // loader_wad2_entry_t
  cvector_t palettes;     // wad2_palette_t
  cvector_t pics;         // wad2_pic_t
  cvector_t flats;        // wad2_flat_t
  cvector_t miptexts;     // wad2_miptext_t
} loader_wad2_data_t;

// uses default palette for this conversion
LOADERS_API
void
wad2_miptext_convert_def(
  const wad2_miptext_t *tex,
  uint32_t mip,
  wad2_ctexture_t *ctex);

LOADERS_API
loader_wad2_data_t *
load_wad2(const char *path);

LOADERS_API
void
free_wad2(loader_wad2_data_t *data);

#ifdef __cplusplus
}
#endif

#endif