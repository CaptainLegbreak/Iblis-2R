// bgs::protocol::profanity::v1::WordFilters::~WordFilters, as protoc wrote it in profanity_filter_config.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/profanity_filter_config.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::profanity::v1::WordFilters::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::profanity::v1::WordFilters::~WordFilters() {
  // @@protoc_insertion_point(destructor:bgs.protocol.profanity.v1.WordFilters)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::profanity::v1::WordFilters::WordFilters() {}

// 0x0000000141283A90 thunk vdtor:bgs::protocol::profanity::v1::WordFilters
