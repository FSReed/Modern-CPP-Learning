#include <chrono>
#include <random>
#include <thread>
#include <vector>
#include <iostream>
#include <functional>

constexpr int TEST_ROUND = 10;
constexpr int WIDTH = 8192;
constexpr int HEIGHT = 4096;

void blur_matrix(std::vector<std::vector<float>> &input, std::vector<std::vector<float>> &output);
void blur_cache_locality_matrix(std::vector<std::vector<float>> &input, std::vector<std::vector<float>> &output);
void blur_redup_matrix(std::vector<std::vector<float>> &input, std::vector<std::vector<float>> &output);
void blur_cache_redup_matrix(std::vector<std::vector<float>> &input, std::vector<std::vector<float>> &output);
void blur_parallel_matrix(std::vector<std::vector<float>> &input, std::vector<std::vector<float>> &output);
void blur_parallel_cache_matrix(std::vector<std::vector<float>> &input, std::vector<std::vector<float>> &output);
auto calc_func(std::function<void(std::vector<std::vector<float>> &,
                                  std::vector<std::vector<float>> &)>
                   func,
               std::vector<std::vector<float>> &input,
               std::vector<std::vector<float>> &output)
    -> std::chrono::milliseconds;
auto check_func(std::vector<std::vector<float>> &input, std::vector<std::vector<float>> &output) -> bool;

int main() {
  std::vector input(HEIGHT, std::vector<float>(WIDTH));
  std::vector comp(HEIGHT, std::vector<float>(WIDTH, 0.0f));
  std::vector output(HEIGHT, std::vector<float>(WIDTH, 0.0f));
  std::random_device rd;  // Seed source
  std::mt19937 gen(rd()); // Mersenne Twister engine
  std::uniform_real_distribution<float> dis(0.0f, 10.0f); // Range [0, 1)
  for (int y = 0; y < HEIGHT; ++y) {
    for (int x = 0; x < WIDTH; ++x) {
      input[y][x] = dis(gen);
    }
  }
  std::cout << "Matrix generated" << std::endl;

  std::cout << "Matrix Size (w x h): " << WIDTH << " x " << HEIGHT << std::endl;
  std::cout << "Test for " << TEST_ROUND << " rounds" << std::endl;
  std::cout << "Native:\t\t\t ";
  auto test_time = calc_func(blur_matrix, input, comp);
  std::cout << "Test time: " << test_time.count() << " ms" << std::endl;

  std::cout << "Redup:\t\t\t ";
  test_time = calc_func(blur_redup_matrix, input, output);
  std::cout << "Test time: " << test_time.count() << " ms" << std::endl;
  if (!check_func(comp, output)) {
    std::cerr << "Wrong result" << std::endl;
  }

  output = std::vector(HEIGHT, std::vector<float>(WIDTH, 0.0f));
  std::cout << "Cache:\t\t\t ";
  test_time = calc_func(blur_cache_locality_matrix, input, output);
  std::cout << "Test time: " << test_time.count() << " ms" << std::endl;
  if (!check_func(comp, output)) {
    std::cerr << "Wrong result" << std::endl;
  }

  output = std::vector(HEIGHT, std::vector<float>(WIDTH, 0.0f));
  std::cout << "Cache Redup:\t\t ";
  test_time = calc_func(blur_cache_redup_matrix, input, output);
  std::cout << "Test time: " << test_time.count() << " ms" << std::endl;
  if (!check_func(comp, output)) {
    std::cerr << "Wrong result" << std::endl;
  }

  output = std::vector(HEIGHT, std::vector<float>(WIDTH, 0.0f));
  std::cout << "Parallel:\t\t ";
  test_time = calc_func(blur_parallel_matrix, input, output);
  std::cout << "Test time: " << test_time.count() << " ms" << std::endl;
  if (!check_func(comp, output)) {
    std::cerr << "Wrong result" << std::endl;
  }

  output = std::vector(HEIGHT, std::vector<float>(WIDTH, 0.0f));
  std::cout << "Parallel Cache:\t\t ";
  test_time = calc_func(blur_parallel_cache_matrix, input, output);
  std::cout << "Test time: " << test_time.count() << " ms" << std::endl;
  if (!check_func(comp, output)) {
    std::cerr << "Wrong result" << std::endl;
  }

  return 0;
}

void blur_matrix(std::vector<std::vector<float>> &input, std::vector<std::vector<float>> &output) {
  int height = input.size();
  int width = input[0].size();

  for (int x = 0; x < width; ++x) {
    int next_x = x + 1 >= width ? width - 1 : x + 1;
    int next_next_x = x + 2 >= width ? width - 1 : x + 2;
    for (int y = 0; y < height; ++y) {
      int next_y = y + 1 >= height ? height - 1 : y + 1;
      int next_next_y = y + 2 >= height ? height - 1 : y + 2;
      output[y][x] += (input[y][x] + input[y][next_x] + input[y][next_next_x] +
                       input[next_y][x] + input[next_y][next_x] + input[next_y][next_next_x] +
                       input[next_next_y][x] + input[next_next_y][next_x] + input[next_next_y][next_next_x]) /9;
    }
  }
}

void blur_redup_matrix(std::vector<std::vector<float>> &input, std::vector<std::vector<float>> &output) {
  int height = input.size();
  int width = input[0].size();

  for (int x = 0; x < width; ++x) {
    int next_x = x + 1 >= width ? width - 1 : x + 1;
    int next_next_x = x + 2 >= width ? width - 1 : x + 2;
      for (int y = 0; y < height; ++y) {
      output[y][x] = (input[y][x] + input[y][next_x] + input[y][next_next_x]) / 3;
    }
  }

  for (int x = 0; x < width; ++x) {
    for (int y = 0; y < height; ++y) {
      int next_y = y + 1 >= height ? height - 1 : y + 1;
      int next_next_y = y + 2 >= height ? height - 1 : y + 2;
      output[y][x] = (output[y][x] + output[next_y][x] + output[next_next_y][x]) / 3;
    }
  }
}

void blur_cache_locality_matrix(std::vector<std::vector<float>> &input, std::vector<std::vector<float>> &output) {
  int height = input.size();
  int width = input[0].size();

  for (int y = 0; y < height; ++y) {
    int next_y = y + 1 >= height ? height - 1 : y + 1;
    int next_next_y = y + 2 >= height ? height - 1 : y + 2;
    for (int x = 0; x < width; ++x) {
      int next_x = x + 1 >= width ? width - 1 : x + 1;
      int next_next_x = x + 2 >= width ? width - 1 : x + 2;
      output[y][x] += (input[y][x] + input[y][next_x] + input[y][next_next_x] +
                       input[next_y][x] + input[next_y][next_x] + input[next_y][next_next_x] +
                       input[next_next_y][x] + input[next_next_y][next_x] + input[next_next_y][next_next_x]) /9;
    }
  }
}

void blur_cache_redup_matrix(std::vector<std::vector<float>> &input, std::vector<std::vector<float>> &output) {
  int height = input.size();
  int width = input[0].size();

  for (int y = 0; y < height; ++y) {
    for (int x = 0; x < width; ++x) {
      int next_x = x + 1 >= width ? width - 1 : x + 1;
      int next_next_x = x + 2 >= width ? width - 1 : x + 2;
      output[y][x] = (input[y][x] + input[y][next_x] + input[y][next_next_x]) / 3;
    }
  }

  for (int y = 0; y < height; ++y) {
    int next_y = y + 1 >= height ? height - 1 : y + 1;
    int next_next_y = y + 2 >= height ? height - 1 : y + 2;
    for (int x = 0; x < width; ++x) {
      output[y][x] = (output[y][x] + output[next_y][x] + output[next_next_y][x]) / 3;
    }
  }
}

void blur_parallel_matrix(std::vector<std::vector<float>> &input, std::vector<std::vector<float>> &output) {
  int height = input.size();
  int width = input[0].size();

  std::vector<std::thread> threads;
  for (int x = 0; x < width; ++x) {
    int next_x = x + 1 >= width ? width - 1 : x + 1;
    int next_next_x = x + 2 >= width ? width - 1 : x + 2;
    threads.emplace_back([&, x, next_x, next_next_x]() {
      for (int y = 0; y < height; ++y) {
        int next_y = y + 1 >= height ? height - 1 : y + 1;
        int next_next_y = y + 2 >= height ? height - 1 : y + 2;
        output[y][x] += (input[y][x] + input[y][next_x] + input[y][next_next_x] +
                        input[next_y][x] + input[next_y][next_x] + input[next_y][next_next_x] +
                        input[next_next_y][x] + input[next_next_y][next_x] + input[next_next_y][next_next_x]) /9;
      }
    });
  }
  for (auto &&thread : threads) {
    thread.join();
  }
}

void blur_parallel_cache_matrix(std::vector<std::vector<float>> &input, std::vector<std::vector<float>> &output) {
  int height = input.size();
  int width = input[0].size();

  std::vector<std::thread> threads;
  for (int y = 0; y < height; ++y) {
    int next_y = y + 1 >= height ? height - 1 : y + 1;
    int next_next_y = y + 2 >= height ? height - 1 : y + 2;
    threads.emplace_back([&, y, next_y, next_next_y]() {
      for (int x = 0; x < width; ++x) {
        int next_x = x + 1 >= width ? width - 1 : x + 1;
        int next_next_x = x + 2 >= width ? width - 1 : x + 2;
        output[y][x] += (input[y][x] + input[y][next_x] + input[y][next_next_x] +
                        input[next_y][x] + input[next_y][next_x] + input[next_y][next_next_x] +
                        input[next_next_y][x] + input[next_next_y][next_x] + input[next_next_y][next_next_x]) /9;
      }
    });
  }
  for (auto &&thread : threads) {
    thread.join();
  }
}

auto calc_func(std::function<void(std::vector<std::vector<float>> &,
                                  std::vector<std::vector<float>> &)>
                   func,
               std::vector<std::vector<float>> &input,
               std::vector<std::vector<float>> &output)
    -> std::chrono::milliseconds {
  std::chrono::milliseconds total_dur(0);

  for (auto i = 0; i < TEST_ROUND; ++i) {
    std::vector tmp_output(input.size(), std::vector<float>(input[0].size(), 0));
    auto start = std::chrono::high_resolution_clock::now();
    func(input, tmp_output);
    auto end = std::chrono::high_resolution_clock::now();
    auto duration =
        std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    total_dur += duration;
    if (i == TEST_ROUND - 1) {
      output = tmp_output;
    }
  }

  return total_dur / TEST_ROUND;
}

auto check_func(std::vector<std::vector<float>> &comp, std::vector<std::vector<float>> &output) -> bool {
  int height = comp.size();
  int width = comp[0].size();

  for (int y = 0; y < height; ++y) {
    for (int x = 0; x < width; ++x) {
      auto tmp = comp[y][x] - output[y][x];
      if (tmp > 1e-3 || tmp < -1e-3) {
        std::cout << "Comp: " << comp[y][x] << "; Output: " << output[y][x] << std::endl;
        std::cout << "Precise: " << comp[y][x] - output[y][x] << std::endl;
        return false;
      }
    }
  }
  return true;
}
