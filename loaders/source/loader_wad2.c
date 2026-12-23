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

      memcpy(tex->pixels[0], data + entry->offset + source->offsets[0], num);
      memcpy(tex->pixels[1], data + entry->offset + source->offsets[1], num/4);
      memcpy(tex->pixels[2], data + entry->offset + source->offsets[2], num/16);
      memcpy(tex->pixels[3], data + entry->offset + source->offsets[3], num/32);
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
