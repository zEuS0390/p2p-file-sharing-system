#include <gtest/gtest.h>
#include <cstring>
#include <string>

#include "p2p_fss/types/MessageHeaders.hpp"
#include "p2p_fss/Utils.hpp"

TEST(Utils, appendBytes)
{
  std::vector<char> payload;
  {
    const std::string msg {"35108ab37859496ab161d37bef3c2c1e"};

    MessageRequestHeader message_request_header;
    message_request_header.message_size = msg.size();
    message_request_header.request_id = 1;

    MessageHeader message_header;
    message_header.type = MessageType::MESSAGE_REQUEST; 
    message_header.payload_size = sizeof(message_request_header);

    Utils::appendBytes(payload, &message_header, sizeof(message_header));
    Utils::appendBytes(payload, &message_request_header, sizeof(message_request_header));
    Utils::appendBytes(payload, msg.c_str(), msg.size());
  }
  {
    MessageHeader message_header {};
    MessageRequestHeader message_request_header {};

    std::memcpy(&message_header, payload.data(), sizeof(MessageHeader));
    std::memcpy(&message_request_header, payload.data()+sizeof(MessageHeader), sizeof(MessageRequestHeader));
    std::string msg {payload.data()+sizeof(MessageHeader)+sizeof(MessageRequestHeader), message_request_header.message_size};

    ASSERT_EQ(message_header.type, MessageType::MESSAGE_REQUEST);
    ASSERT_EQ(message_request_header.request_id, 1);
    ASSERT_STREQ(msg.c_str(), "35108ab37859496ab161d37bef3c2c1e");
  }
}

