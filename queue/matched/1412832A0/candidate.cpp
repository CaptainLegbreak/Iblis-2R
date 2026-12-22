// bgs::protocol::profanity::v1::WordFilter::~WordFilter, as protoc wrote it in profanity_filter_config.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/profanity_filter_config.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::profanity::v1::WordFilter::SharedDtor() {
  if (type_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete type_;
  }
  if (regex_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete regex_;
  }
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::profanity::v1::WordFilter::~WordFilter() {
  // @@protoc_insertion_point(destructor:bgs.protocol.profanity.v1.WordFilter)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::profanity::v1::WordFilter::WordFilter() {}

// 0x00000001412832A0 thunk vdtor:bgs::protocol::profanity::v1::WordFilter
