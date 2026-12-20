#include <future>
#include <gtest/gtest.h>
#include <unordered_map>

#include "p2p_fss/ThreadPool.hpp"

inline long long int fibonacciNumberOptimized(long long int n)
{
  static std::unordered_map<long long int, long long int> hash_map;

  if (hash_map.find(n) != hash_map.end())
    return hash_map[n];

  if (n <= 1)
  {
    hash_map[n] = n;
    return n;
  }

  long long int res {fibonacciNumberOptimized(n-2) + fibonacciNumberOptimized(n-1)};
  hash_map[n] = res;
  return res;
}

TEST(ThreadPool, FibonacciNumberOptimized)
{
  ThreadPool thread_pool;
  std::future<long long int> future {thread_pool.execute(fibonacciNumberOptimized, 45)};
  long long int value {future.get()};
  ASSERT_EQ(value, 1134903170);
}

