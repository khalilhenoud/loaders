/**
 * @file main.cpp
 * @author khalilhenoud@gmail.com
 * @brief
 * @version 0.1
 * @date 2023-01-03
 *
 * @copyright Copyright (c) 2023
 *
 */
#include <algorithm>
#include <cassert>
#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <vector>
#include <loaders/loader_ase.h>
#include <loaders/loader_csv.h>
#include <loaders/loader_png.h>
#include <loaders/loader_wad2.h>
#include <library/allocator/allocator.h>
#include <library/filesystem/io.h>
#include <library/streams/binary_stream.h>
#include <texture/texture_asset.h>


std::vector<uintptr_t> allocated;

void* allocate(size_t size)
{
  void* block = malloc(size);
  allocated.push_back(uintptr_t(block));
  return block;
}

void* container_allocate(size_t count, size_t elem_size)
{
  void* block = calloc(count, elem_size);
  allocated.push_back(uintptr_t(block));
  return block;
}

void free_block(void* block)
{
  allocated.erase(
    std::remove_if(
      allocated.begin(),
      allocated.end(),
      [=](uintptr_t elem) { return (uintptr_t)block == elem; }),
    allocated.end());
  free(block);
}

void test_ase(const char* path, const allocator_t* allocator)
{
  std::cout << "loading ase: " << path << std::endl;
  loader_ase_data_t* data = load_ase(path, allocator);
  free_ase(data, allocator);

  assert(allocated.size() == 0 && "memory leak detected!");
  std::cout << "loading successful" << std::endl;
}

void test_csv(const char* path, const allocator_t* allocator)
{
  std::cout << "loading csv: " << path << std::endl;
  loader_csv_font_data_t* data = load_csv(path, allocator);
  free_csv(data, allocator);

  assert(allocated.size() == 0 && "memory leak detected!");
  std::cout << "loading successful" << std::endl;
}

void test_png(const char* path, const allocator_t* allocator)
{
  std::cout << "loading png: " << path << std::endl;
  loader_png_data_t* data = load_png(path, allocator);
  free_png(data, allocator);

  assert(allocated.size() == 0 && "memory leak detected!");
  std::cout << "loading successful" << std::endl;
}

inline
void
ensure_directory(const std::string &directory)
{
  if (std::filesystem::exists(directory))
    return;

  bool success = std::filesystem::create_directory(directory);
  assert(success && "failed to create the directory");
}

inline
void
write_to_file(const binary_stream_t &stream, const std::string &target)
{
  file_open_flags_t flags =
  file_open_flags_t(FILE_OPEN_MODE_WRITE | FILE_OPEN_MODE_BINARY);
  file_handle_t file = open_file(target.c_str(), flags);
  assert(file);
  write_buffer(
    file,
    stream.data->data, stream.data->elem_data.size, stream.data->size);
  close_file(file);
}

inline
void
write_to_file(
  const std::string &target_dir,
  void *asset,
  fn_serialize_t serialize,
  fn_get_dir_t get_dir,
  const std::string &name,
  const std::string &extension)
{
  binary_stream_t stream;
  binary_stream_def(&stream);
  binary_stream_setup(&stream, &g_default_allocator);
  serialize(asset, &stream);

  std::string target_bin = target_dir + "\\" + get_dir();
  ensure_directory(target_bin);
  std::string target_file = target_bin + "\\" + name + "." + extension;
  write_to_file(stream, target_file);

  binary_stream_cleanup(&stream);
}

void test_wad(const char* path, const allocator_t* allocator)
{
  std::cout << "loading wad: " << path << std::endl;
  loader_wad2_data_t *data = load_wad2(path);
#if 0
  // convert and serialize the textures
  texture_asset_t asset;
  texture_asset_def(&asset);
  cvector_setup2(&asset.buffer, uint8_t);
  asset.format = TEXTURE_FORMAT_RGBA;

  wad2_ctexture_t ctexture;
  cvector_def(&ctexture.pixels);
  for (uint32_t i = 0; i < data->miptexts.size; ++i) {
    wad2_miptext_convert_def(
      cvector_as(&data->miptexts, i, wad2_miptext_t), 0, &ctexture);

    asset.width = ctexture.width;
    asset.height = ctexture.height;
    cvector_resize(&asset.buffer, ctexture.pixels.size);
    memcpy(asset.buffer.data, ctexture.pixels.data, ctexture.pixels.size);
    write_to_file(
      "F:\\data\\tmp",
      &asset,
      texture_asset_serialize, texture_asset_get_dir, ctexture.name, "bin");
  }

  texture_asset_cleanup(&asset, &g_default_allocator);
  cvector_cleanup2(&ctexture.pixels);
#endif
  free_wad2(data);

  assert(allocated.size() == 0 && "memory leak detected!");
  std::cout << "loading successful" << std::endl;
}

int main(int argc, char *argv[])
{
  assert(argc >= 2 && "provide path to ase file!");
  const char *ase_file = argv[1];
  assert(argc >= 3 && "provide path to csv file!");
  const char *csv_file = argv[2];
  assert(argc >= 4 && "provide path to png file!");
  const char *png_file = argv[3];
  assert(argc >= 5 && "provide path to wad file!");
  const char *wad_file = argv[4];

  allocator_t allocator;
  allocator.mem_alloc = allocate;
  allocator.mem_cont_alloc = container_allocate;
  allocator.mem_free = free_block;
  allocator.mem_alloc_alligned = NULL;
  allocator.mem_realloc = NULL;

  // test_ase(ase_file, &allocator);
  // test_csv(csv_file, &allocator);
  // test_png(png_file, &allocator);
  test_wad(wad_file, &allocator);

  return 0;
}