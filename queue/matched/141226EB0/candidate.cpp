// bgs::protocol::ContentHandle::~ContentHandle, as protoc wrote it in content_handle_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_DTOR __declspec(noinline)
#include "bgs/low/pb/client/content_handle_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::ContentHandle::SharedDtor() {
  if (hash_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete hash_;
  }
  if (proto_url_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete proto_url_;
  }
  if (this != default_instance_) {
  }
}

// 0x0000000141226EB0
IBLIS_DTOR bgs::protocol::ContentHandle::~ContentHandle() {
  // @@protoc_insertion_point(destructor:bgs.protocol.ContentHandle)
  SharedDtor();
}
