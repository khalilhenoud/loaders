/**
 * @file loader_wad2.c
 * @author khalilhenoud@gmail.com
 * @brief
 * @version 0.1
 * @date 2026-12-20
 *
 * @copyright Copyright (c) 2026
 *
 */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <loaders/loader_wad2.h>
#include <loaders/utils.h>
#include <library/allocator/allocator.h>

#define PALETTES_TYPE       '@'
#define PICS_TYPE           'B'
#define PICS_FLATS          'E'
#define PICS_MIPTEXT        'D'
#define PRELEN              5
#define POSTLEN             4


static
const wad2_palette_t quake_palette = {
    /* 0x00 - 0x0F: Grayscale */
    {  0,   0,   0}, { 15,  15,  15}, { 31,  31,  31}, { 47,  47,  47},
    { 63,  63,  63}, { 75,  75,  75}, { 91,  91,  91}, {107, 107, 107},
    {123, 123, 123}, {139, 139, 139}, {155, 155, 155}, {171, 171, 171},
    {187, 187, 187}, {203, 203, 203}, {219, 219, 219}, {235, 235, 235},

    /* 0x10 - 0x1F: Brown (Default player shirt color range) */
    { 15,  11,   7}, { 23,  15,  11}, { 31,  23,  11}, { 39,  27,  15},
    { 47,  35,  19}, { 55,  43,  23}, { 63,  47,  23}, { 75,  55,  27},
    { 83,  59,  27}, { 91,  67,  31}, { 99,  75,  31}, {107,  83,  31},
    {115,  87,  31}, {123,  95,  35}, {131, 103,  35}, {143, 111,  35},

    /* 0x20 - 0x2F: Steel blue */
    { 11,  11,  15}, { 19,  19,  27}, { 27,  27,  39}, { 39,  39,  51},
    { 47,  47,  63}, { 55,  55,  75}, { 63,  63,  87}, { 71,  71, 103},
    { 79,  79, 115}, { 91,  91, 127}, { 99,  99, 139}, {107, 107, 151},
    {115, 115, 163}, {123, 123, 175}, {131, 131, 187}, {139, 139, 203},

    /* 0x30 - 0x3F: Olive green */
    {  0,   0,   0}, {  7,   7,   0}, { 11,  11,   0}, { 19,  19,   0},
    { 27,  27,   0}, { 35,  35,   0}, { 43,  43,   7}, { 47,  47,   7},
    { 55,  55,   7}, { 63,  63,   7}, { 71,  71,   7}, { 75,  75,  11},
    { 83,  83,  11}, { 91,  91,  11}, { 99,  99,  11}, {107, 107,  15},

    /* 0x40 - 0x4F: Dark red */
    {  7,   0,   0}, { 15,   0,   0}, { 23,   0,   0}, { 31,   0,   0},
    { 39,   0,   0}, { 47,   0,   0}, { 55,   0,   0}, { 63,   0,   0},
    { 71,   0,   0}, { 79,   0,   0}, { 87,   0,   0}, { 95,   0,   0},
    {103,   0,   0}, {111,   0,   0}, {119,   0,   0}, {127,   0,   0},

    /* 0x50 - 0x5F: Ocher / Mustard */
    { 19,  19,   0}, { 27,  27,   0}, { 35,  35,   0}, { 47,  43,   0},
    { 55,  47,   0}, { 67,  55,   0}, { 75,  59,   7}, { 87,  67,   7},
    { 95,  71,   7}, {107,  75,  11}, {119,  83,  15}, {131,  87,  19},
    {139,  91,  19}, {151,  95,  27}, {163,  99,  31}, {175, 103,  35},

    /* 0x60 - 0x6F: Gold / Orange (Default player pants color range) */
    { 35,  19,   7}, { 47,  23,  11}, { 59,  31,  15}, { 75,  35,  19},
    { 87,  43,  23}, { 99,  47,  31}, {115,  55,  35}, {127,  59,  43},
    {143,  67,  51}, {159,  79,  51}, {175,  99,  47}, {191, 119,  47},
    {207, 143,  43}, {223, 171,  39}, {239, 203,  31}, {255, 243,  27},

    /* 0x70 - 0x7F: Tan / Flesh */
    { 11,   7,   0}, { 27,  19,   0}, { 43,  35,  15}, { 55,  43,  19},
    { 71,  51,  27}, { 83,  55,  35}, { 99,  63,  43}, {111,  71,  51},
    {127,  83,  63}, {139,  95,  71}, {155, 107,  83}, {167, 123,  95},
    {183, 135, 107}, {195, 147, 123}, {211, 163, 139}, {227, 179, 151},

    /* 0x80 - 0x8F: Pale violet (light -> dark) */
    {171, 139, 163}, {159, 127, 151}, {147, 115, 135}, {139, 103, 123},
    {127,  91, 111}, {119,  83,  99}, {107,  75,  87}, { 95,  63,  75},
    { 87,  55,  67}, { 75,  47,  55}, { 67,  39,  47}, { 55,  31,  35},
    { 43,  23,  27}, { 35,  19,  19}, { 23,  11,  11}, { 15,   7,   7},

    /* 0x90 - 0x9F: Magenta / Purple (light -> dark) */
    {187, 115, 159}, {175, 107, 143}, {163,  95, 131}, {151,  87, 119},
    {139,  79, 107}, {127,  75,  95}, {115,  67,  83}, {107,  59,  75},
    { 95,  51,  63}, { 83,  43,  55}, { 71,  35,  43}, { 59,  31,  35},
    { 47,  23,  27}, { 35,  19,  19}, { 23,  11,  11}, { 15,   7,   7},

    /* 0xA0 - 0xAF: Warm beige (light -> dark) */
    {219, 195, 187}, {203, 179, 167}, {191, 163, 155}, {175, 151, 139},
    {163, 135, 123}, {151, 123, 111}, {135, 111,  95}, {123,  99,  83},
    {107,  87,  71}, { 95,  75,  59}, { 83,  63,  51}, { 67,  51,  39},
    { 55,  43,  31}, { 39,  31,  23}, { 27,  19,  15}, { 15,  11,   7},

    /* 0xB0 - 0xBF: Slate green / Teal (light -> dark) */
    {111, 131, 123}, {103, 123, 111}, { 95, 115, 103}, { 87, 107,  95},
    { 79,  99,  87}, { 71,  91,  79}, { 63,  83,  71}, { 55,  75,  63},
    { 47,  67,  55}, { 43,  59,  47}, { 35,  51,  39}, { 31,  43,  31},
    { 23,  35,  23}, { 15,  27,  19}, { 11,  19,  11}, {  7,  11,   7},

    /* 0xC0 - 0xCF: Bright yellow (light -> dark) */
    {255, 243,  27}, {239, 223,  23}, {219, 203,  19}, {203, 183,  15},
    {187, 167,  15}, {171, 151,  11}, {155, 131,   7}, {139, 115,   7},
    {123,  99,   7}, {107,  83,   0}, { 91,  71,   0}, { 75,  55,   0},
    { 59,  43,   0}, { 43,  31,   0}, { 27,  15,   0}, { 11,   7,   0},

    /* 0xD0 - 0xDF: Bright blue (light -> dark) */
    {  0,   0, 255}, { 11,  11, 239}, { 19,  19, 223}, { 27,  27, 207},
    { 35,  35, 191}, { 43,  43, 175}, { 47,  47, 159}, { 47,  47, 143},
    { 47,  47, 127}, { 47,  47, 111}, { 47,  47,  95}, { 43,  43,  79},
    { 35,  35,  63}, { 27,  27,  47}, { 19,  19,  31}, { 11,  11,  15},

    /* 0xE0 - 0xEF: Fullbright fire / lava (dark -> light) */
    { 43,   0,   0}, { 59,   0,   0}, { 75,   7,   0}, { 95,   7,   0},
    {111,  15,   0}, {127,  23,   7}, {147,  31,   7}, {163,  39,  11},
    {183,  51,  15}, {195,  75,  27}, {207,  99,  43}, {219, 127,  59},
    {227, 151,  79}, {231, 171,  95}, {239, 191, 119}, {247, 211, 139},

    /* 0xF0 - 0xFF: Fullbright glowing colors & transparency */
    {167, 123,  59}, {183, 155,  55}, {199, 195,  55}, {231, 227,  87},
    {127, 191, 255}, {171, 231, 255}, {215, 255, 255}, {103,   0,   0},
    {139,   0,   0}, {179,   0,   0}, {215,   0,   0}, {255,   0,   0},
    {255, 243, 147}, {255, 247, 199}, {255, 255, 255}, {159,  91,  83}
};

static
void
flip_copy(uint8_t *dst, const uint8_t *src, uint32_t width, uint32_t height)
{
  for (uint32_t i = 0; i < height; ++i)
    memcpy(&dst[(height - i - 1) * width], src + width * i, width);
}

static
loader_wad2_data_t *
read_wad2(const char *data)
{
  loader_wad2_data_t *wad2 =
    (loader_wad2_data_t *)g_default_allocator.mem_alloc(
      sizeof(loader_wad2_data_t));

  memcpy(&wad2->header, data, sizeof(loader_wad2_header_t));
  char ID[4] = {'W', 'A', 'D', '2'};
  assert(!strncmp(ID, wad2->header.id, sizeof(ID)));

  cvector_setup2(&wad2->entries, loader_wad2_entry_t);
  cvector_resize(&wad2->entries, wad2->header.entry_count);
  memcpy(
    wad2->entries.data,
    data + wad2->header.offset,
    sizeof(loader_wad2_entry_t) * wad2->header.entry_count);

  // count the entry types we care about.
  uint32_t counts[4] = { 0 };
  for (uint32_t i = 0, count = wad2->entries.size; i < count; ++i) {
    loader_wad2_entry_t *entry = cvector_as(
      &wad2->entries, i, loader_wad2_entry_t);

    if (entry->type == PALETTES_TYPE)
      counts[0]++;
    else if (entry->type == PICS_TYPE)
      counts[1]++;
    else if (entry->type == PICS_FLATS)
      counts[2]++;
    else if (entry->type == PICS_MIPTEXT)
      counts[3]++;
  }

  // load all the entries.
  cvector_setup2(&wad2->palettes, wad2_palette_t);
  cvector_resize(&wad2->palettes, counts[0]);
  cvector_setup2(&wad2->pics, wad2_pic_t);
  cvector_resize(&wad2->pics, counts[1]);
  cvector_setup2(&wad2->flats, wad2_flat_t);
  cvector_resize(&wad2->flats, counts[2]);
  cvector_setup2(&wad2->miptexts, wad2_miptext_t);
  cvector_resize(&wad2->miptexts, counts[3]);

  uint32_t indices[4] = { 0 };
  for (uint32_t i = 0, count = wad2->entries.size; i < count; ++i) {
    loader_wad2_entry_t *entry = cvector_as(
      &wad2->entries, i, loader_wad2_entry_t);

    if (entry->type == PALETTES_TYPE) {
      uint32_t index = indices[0]++;
      wad2_palette_t *palette = cvector_as(
        &wad2->palettes, index, wad2_palette_t);

      wad2_palette_t *source = (wad2_palette_t *)(data + entry->offset);
      memcpy(palette, source, sizeof(wad2_palette_t));

    } else if (entry->type == PICS_TYPE) {
      uint32_t index = indices[1]++;
      wad2_pic_t *pics = cvector_as(&wad2->pics, index, wad2_pic_t);
      wad2_pic_t *source = (wad2_pic_t *)(data + entry->offset);

      pics->width = source->width;
      pics->height = source->height;
      uint32_t num = source->width * source->height;
      pics->pixels = (uint8_t *)g_default_allocator.mem_alloc(num);
      memcpy(pics->pixels, source->pixels, num);

    } else if (entry->type == PICS_FLATS) {
      uint32_t index = indices[2]++;
      wad2_flat_t *flat = cvector_as(&wad2->flats, index, wad2_flat_t);
      const char *source = data + entry->offset;

      flat->size = entry->size;
      flat->data = (uint8_t *)g_default_allocator.mem_alloc(flat->size);
      memcpy(flat->data, source, flat->size);

    } else if (entry->type == PICS_MIPTEXT) {
      uint32_t index = indices[3]++;
      wad2_miptext_t *tex = cvector_as(&wad2->miptexts, index, wad2_miptext_t);
      wad2_miptext_raw_t *source = (wad2_miptext_raw_t *)(data + entry->offset);

      memcpy(tex->name, source->name, sizeof(tex->name));
      tex->width = source->width;
      tex->height = source->height;
      uint32_t num = tex->width * tex->height;
      tex->pixels[0] = (uint8_t *)g_default_allocator.mem_alloc(num);
      tex->pixels[1] = (uint8_t *)g_default_allocator.mem_alloc(num/4);
      tex->pixels[2] = (uint8_t *)g_default_allocator.mem_alloc(num/16);
      tex->pixels[3] = (uint8_t *)g_default_allocator.mem_alloc(num/32);

      flip_copy(
        tex->pixels[0], data + entry->offset + source->offsets[0],
        tex->width, tex->height);
      flip_copy(
        tex->pixels[1], data + entry->offset + source->offsets[1],
        tex->width >> 1, tex->height >> 1);
      flip_copy(
        tex->pixels[2], data + entry->offset + source->offsets[2],
        tex->width >> 2, tex->height >> 2);
      flip_copy(
        tex->pixels[3], data + entry->offset + source->offsets[3],
        tex->width >> 3, tex->height >> 3);
    }
  }

  return wad2;
}

loader_wad2_data_t *
load_wad2(const char *path)
{
  assert(path);

  size_t file_size = 0;
  const char *data = read_file(path, &file_size);
  loader_wad2_data_t *wad2 = read_wad2(data);
  g_default_allocator.mem_free((void*)data);
  return wad2;
}

static
void
pic_cleanup(
  void *ptr,
  const allocator_t *allocator)
{
  assert(ptr && allocator);

  wad2_pic_t *pic = (wad2_pic_t *)ptr;
  allocator->mem_free(pic->pixels);
  memset(pic, 0, sizeof(wad2_pic_t));
}

static
void
flat_cleanup(
  void *ptr,
  const allocator_t *allocator)
{
  assert(ptr && allocator);

  wad2_flat_t *flat = (wad2_flat_t *)ptr;
  allocator->mem_free(flat->data);
  memset(flat, 0, sizeof(wad2_flat_t));
}

static
void
miptext_cleanup(
  void *ptr,
  const allocator_t *allocator)
{
  assert(ptr && allocator);

  wad2_miptext_t *miptext = (wad2_miptext_t *)ptr;
  allocator->mem_free(miptext->pixels[0]);
  allocator->mem_free(miptext->pixels[1]);
  allocator->mem_free(miptext->pixels[2]);
  allocator->mem_free(miptext->pixels[3]);
  memset(miptext, 0, sizeof(wad2_miptext_t));
}

void
free_wad2(loader_wad2_data_t *data)
{
  assert(data);

  cvector_cleanup2(&data->entries);
  cvector_cleanup2(&data->palettes);
  cvector_cleanup_func(&data->pics, NULL, pic_cleanup);
  cvector_cleanup_func(&data->flats, NULL, flat_cleanup);
  cvector_cleanup_func(&data->miptexts, NULL, miptext_cleanup);
  g_default_allocator.mem_free(data);
}

void
wad2_miptext_convert_def(
  const wad2_miptext_t *tex,
  uint32_t mip,
  wad2_ctexture_t *ctex)
{
  assert(tex && ctex && mip <= 3);

  if (cvector_is_def(&ctex->pixels))
    cvector_setup2(&ctex->pixels, uint8_t);

  cvector_clear(&ctex->pixels);
  memset(ctex->name, 0, sizeof(ctex->name));

  switch (tex->name[0]) {
    case '*':
      memcpy(ctex->name, "star_", PRELEN);
      memcpy(ctex->name + PRELEN, &tex->name[1], strlen(&tex->name[1]));
    break;
    case '+':
      memcpy(ctex->name, "plus_", PRELEN);
      memcpy(ctex->name + PRELEN, &tex->name[1], strlen(&tex->name[1]));
    break;
    case '-':
      memcpy(ctex->name, "minu_", PRELEN);
      memcpy(ctex->name + PRELEN, &tex->name[1], strlen(&tex->name[1]));
    break;
    case '/':
      memcpy(ctex->name, "divd_", PRELEN);
      memcpy(ctex->name + PRELEN, &tex->name[1], strlen(&tex->name[1]));
    break;
    default:
      memcpy(ctex->name, tex->name, strlen(tex->name));
  }

  // set this flag to non-zero if any of the pixels are within [224-255]
  uint32_t fbr_flag = 0;
  ctex->width = tex->width >> mip;
  ctex->height = tex->height >> mip;
  uint32_t total_pixels = ctex->width * ctex->height;
  uint32_t total_bytes = total_pixels * 4; // rgba
  cvector_resize(&ctex->pixels, total_bytes);

  // copy over the pixels modified by the default palette 'quake_palette'
  uint8_t *dst = ctex->pixels.data;
  uint8_t *src = tex->pixels[mip];

  for (uint32_t i = 0, j = 0; i < total_pixels; ++i, j += 4) {
    uint8_t index = src[i];
    wad2_color_t color = quake_palette[index];
    fbr_flag |= index >= 224;
    dst[j + 0] = color.r;
    dst[j + 1] = color.g;
    dst[j + 2] = color.b;
    dst[j + 3] = 0xFF;
  }

  if (fbr_flag)
    memcpy(ctex->name + strlen(ctex->name), "_fbr", POSTLEN);
}