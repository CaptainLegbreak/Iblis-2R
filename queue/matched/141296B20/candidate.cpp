// bgs::protocol::BGSMessageOptions::~BGSMessageOptions, as protoc wrote it in message_options.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/global_extensions/message_options.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::BGSMessageOptions::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::BGSMessageOptions::~BGSMessageOptions() {
  // @@protoc_insertion_point(destructor:bgs.protocol.BGSMessageOptions)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::BGSMessageOptions::BGSMessageOptions() {}

// 0x0000000141296B20 thunk vdtor:bgs::protocol::BGSMessageOptions
