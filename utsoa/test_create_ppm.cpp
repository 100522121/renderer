#include <gtest/gtest.h>

#include "../soa/include/create_ppm.hpp"
#include "../soa/include/structs.hpp"
#include "ppm.hpp"
#include <cstddef>  // Para size_t
#include <cstdint>  // Para uint8_t
#include <vector>

using rendering::create_ppm_from_soa;

TEST(CreatePpm_FromSoa, EmptyChannelsProducesEmptyImage) {
  rendering::SOAChannels channels{};
  std::vector<uint8_t> r, g, b;
  channels.r = &r;
  channels.g = &g;
  channels.b = &b;

  ImagePPM const img = create_ppm_from_soa(0, 0, channels);
  EXPECT_EQ(img.width, 0);
  EXPECT_EQ(img.height, 0);
  EXPECT_EQ(img.pixels.size(), 0U);
}

TEST(CreatePpm_FromSoa, CopiesAllPixelsInOrder) {
  rendering::SOAChannels channels{};
  std::vector<uint8_t> r = {10, 20, 30, 40};
  std::vector<uint8_t> g = {11, 21, 31, 41};
  std::vector<uint8_t> b = {12, 22, 32, 42};
  channels.r             = &r;
  channels.g             = &g;
  channels.b             = &b;

  int const width  = 2;
  int const height = 2;
  ImagePPM img     = create_ppm_from_soa(width, height, channels);

  EXPECT_EQ(img.width, width);
  EXPECT_EQ(img.height, height);
  ASSERT_EQ(img.pixels.size(), 4U);

  // verify order and channel mapping
  EXPECT_EQ(img.pixels[0].r, 10);
  EXPECT_EQ(img.pixels[0].g, 11);
  EXPECT_EQ(img.pixels[0].b, 12);

  EXPECT_EQ(img.pixels[1].r, 20);
  EXPECT_EQ(img.pixels[1].g, 21);
  EXPECT_EQ(img.pixels[1].b, 22);

  EXPECT_EQ(img.pixels[2].r, 30);
  EXPECT_EQ(img.pixels[2].g, 31);
  EXPECT_EQ(img.pixels[2].b, 32);

  EXPECT_EQ(img.pixels[3].r, 40);
  EXPECT_EQ(img.pixels[3].g, 41);
  EXPECT_EQ(img.pixels[3].b, 42);
}

TEST(CreatePpm_FromSoa, SizeMismatchKeepsAllChannelEntries) {
  rendering::SOAChannels channels{};
  std::vector<uint8_t> r = {1, 2, 3, 4, 5, 6};
  std::vector<uint8_t> g = {10, 20, 30, 40, 50, 60};
  std::vector<uint8_t> b = {100, 200, 44, 144, 244, 88};
  channels.r             = &r;
  channels.g             = &g;
  channels.b             = &b;

  // width*height is 2, but channels contain 6 entries -> function should copy all entries
  ImagePPM img = create_ppm_from_soa(2, 1, channels);
  EXPECT_EQ(img.width, 2);
  EXPECT_EQ(img.height, 1);
  ASSERT_EQ(img.pixels.size(), 6U);

  for (size_t i = 0; i < r.size(); ++i) {
    EXPECT_EQ(img.pixels[i].r, r[i]);
    EXPECT_EQ(img.pixels[i].g, g[i]);
    EXPECT_EQ(img.pixels[i].b, b[i]);
  }
}

TEST(CreatePpm_FromSoa, HandlesNegativeAndLargeValues) {
  rendering::SOAChannels channels{};
  std::vector<uint8_t> r = {static_cast<uint8_t>(-1), static_cast<uint8_t>(255)};
  std::vector<uint8_t> g = {static_cast<uint8_t>(-2), static_cast<uint8_t>(128)};
  std::vector<uint8_t> b = {static_cast<uint8_t>(-3), static_cast<uint8_t>(64)};
  channels.r             = &r;
  channels.g             = &g;
  channels.b             = &b;

  ImagePPM img = create_ppm_from_soa(2, 1, channels);
  ASSERT_EQ(img.pixels.size(), 2U);
  EXPECT_EQ(img.pixels[0].r, 255);
  EXPECT_EQ(img.pixels[0].g, 254);
  EXPECT_EQ(img.pixels[0].b, 253);

  EXPECT_EQ(img.pixels[1].r, 255);
  EXPECT_EQ(img.pixels[1].g, 128);
  EXPECT_EQ(img.pixels[1].b, 64);
}
