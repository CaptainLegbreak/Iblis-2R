// bgs::protocol::MessageId::~MessageId, as protoc wrote it in message_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/message_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::MessageId::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::MessageId::~MessageId() {
  // @@protoc_insertion_point(destructor:bgs.protocol.MessageId)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::MessageId::MessageId() {}

// 0x00000001412A6680 thunk vdtor:bgs::protocol::MessageId
