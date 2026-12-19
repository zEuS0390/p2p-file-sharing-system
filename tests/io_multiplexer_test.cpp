#include "p2p_fss/IOMultiplexer.hpp"
#include <gtest/gtest.h>
#include <sys/eventfd.h>
#include <unistd.h>

IOMultiplexer io_multiplexer;

TEST(IOMultiplexer, CreateFD)
{
  int fd (io_multiplexer.createFD());
  ASSERT_NE(fd, -1);
  close(fd);
}

TEST(IOMultiplexer, AddFD)
{
  int fd {io_multiplexer.createFD()};
  ASSERT_NE(fd, -1);

  int status {io_multiplexer.addFD(fd)};
  ASSERT_EQ(status, 0);

  close(fd);
}

TEST(IOMultiplexer, RemoveFD)
{
  int fd {io_multiplexer.createFD()};
  ASSERT_NE(fd, -1);

  int add_status {io_multiplexer.addFD(fd)};
  ASSERT_EQ(add_status, 0);

  int remove_status {io_multiplexer.removeFD(fd)};
  ASSERT_EQ(remove_status, 0);

  close(fd);
}

TEST(IOMultiplexer, WriteFD)
{
  int fd {io_multiplexer.createFD()};
  ASSERT_NE(fd, -1);

  int add_status {io_multiplexer.addFD(fd)};
  ASSERT_EQ(add_status, 0);

  std::uint64_t expected_value {9999};
  int write_status {io_multiplexer.writeFD(fd, &expected_value, sizeof(expected_value))};
  ASSERT_EQ(write_status, 0);

  int remove_status {io_multiplexer.removeFD(fd)};
  ASSERT_EQ(remove_status, 0);

  close(fd);
}

TEST(IOMultiplexer, ReadFD)
{
  int fd {io_multiplexer.createFD()};
  ASSERT_NE(fd, -1);

  int add_status {io_multiplexer.addFD(fd)};
  ASSERT_EQ(add_status, 0);

  std::uint64_t expected_value {1234};
  int write_status {io_multiplexer.writeFD(fd, &expected_value, sizeof(expected_value))};
  ASSERT_EQ(write_status, 0);

  std::uint64_t value {};
  int read_status {io_multiplexer.readFD(fd, &value, sizeof(value))};
  ASSERT_EQ(read_status, 0);
  ASSERT_EQ(value, expected_value);

  int remove_status {io_multiplexer.removeFD(fd)};
  ASSERT_EQ(remove_status, 0);

  close(fd);
}

TEST(IOMultiplexer, ModifyFDSettings)
{
  int fd {io_multiplexer.createFD()};
  ASSERT_NE(fd, -1);

  int add_status {io_multiplexer.addFD(fd)};
  ASSERT_EQ(add_status, 0);

  epoll_event ev {};
  ev.events = EPOLLOUT;
  ev.data.fd = fd;

  int modify_status {io_multiplexer.modifyFDSettings(fd, ev)};
  ASSERT_EQ(modify_status, 0);

  int remove_status {io_multiplexer.removeFD(fd)};
  ASSERT_EQ(remove_status, 0);

  close(fd);
}

