#include <sys/epoll.h>
#include <stdexcept>
#include <sys/eventfd.h>
#include <unistd.h>
#include <iostream>
#include <cstring>

#include "p2p_fss/IOMultiplexer.hpp"

IOMultiplexer::IOMultiplexer():
  m_epfd{-1}
{
  m_epfd.store(::epoll_create1(0));

  if (m_epfd.load() == -1)
    throw std::runtime_error("couldn't create epoll instance.");
}

IOMultiplexer::~IOMultiplexer()
{
  ::close(m_epfd);
}

int IOMultiplexer::createFD() const
{
  int fd {::eventfd(0, EFD_NONBLOCK | EFD_CLOEXEC)};

  if (fd == -1)
    throw std::runtime_error("eventfd (fd) error.");

  return fd;
}

int IOMultiplexer::addFD(int fd) const
{
  ::epoll_event ep_event {};
  ep_event.events = EPOLLIN;
  ep_event.data.fd = fd;

  if (::epoll_ctl(m_epfd, EPOLL_CTL_ADD, fd, &ep_event) == -1)
  {
    std::cout << "IOMultiplexer::addFD: couldn't add fd to epoll." << std::endl;
    return -1;
  }

  return 0;
}

int IOMultiplexer::readFD(int fd, void *buffer, std::size_t buffer_size) const
{
  if (::read(fd, buffer, buffer_size) == -1)
  {
    if (errno != EAGAIN && errno != EWOULDBLOCK)
      std::cerr << "read command fd" << std::endl;

    return -1;
  }
  return 0;
}

int IOMultiplexer::writeFD(int fd, const void *buffer, std::size_t buffer_size) const
{
  if (::write(fd, buffer, buffer_size) == -1)
  {
    if (errno != EAGAIN && errno != EWOULDBLOCK)
      std::cerr << "write command fd" << std::endl;

    return -1;
  }
  return 0;
}

int IOMultiplexer::removeFD(int fd) const
{
  if (::epoll_ctl(m_epfd, EPOLL_CTL_DEL, fd, nullptr) == -1)
  {
    std::cout << "IOMultiplexer::removeFD: couldn't remove fd from epoll." << std::endl;

    return -1;
  }
  return 0;
}

int IOMultiplexer::modifyFDSettings(int fd, epoll_event& ev) const
{
  if (::epoll_ctl(m_epfd, EPOLL_CTL_MOD, fd, &ev) == -1)
  {
    std::cout << "eventfd: couldn't modify fd settings to epoll." << std::endl;

    return -1;
  }
  return 0;
}

