#include <gtest/gtest.h>
#include <unordered_map>

#include "p2p_fss/ThreadPool.hpp"

long long int fibonacciNumberOptimized(long long int n)
{
  static std::unordered_map<long long int, long long int> hmap;
  if (hmap.find(n) != hmap.end())
    return hmap[n];
  if (n <= 1)
  {
    hmap[n] = n;
    return n;
  }
  long long int res {
    fibonacciNumberOptimized(n-2) + fibonacciNumberOptimized(n-1)
  };
  hmap[n] = res;
  return res;
}

TEST(ThreadPool, FibonacciNumber)
{
  ThreadPool thread_pool;
  std::future<long long int> future {
    thread_pool.execute(fibonacciNumberOptimized, 45)
  };
  long long int value {future.get()};
  ASSERT_EQ(value, 1134903170);
}

