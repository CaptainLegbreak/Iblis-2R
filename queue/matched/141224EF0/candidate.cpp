// bgs::protocol::resources::v1::GetTitleIconsResponse::New, as protoc wrote it in resource_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/resource_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::resources::v1::GetTitleIconsResponse::SharedCtor() {
  _cached_size_ = 0;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::resources::v1::GetTitleIconsResponse::GetTitleIconsResponse()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.resources.v1.GetTitleIconsResponse)
}

IBLIS_SHDTOR void bgs::protocol::resources::v1::GetTitleIconsResponse::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::resources::v1::GetTitleIconsResponse::~GetTitleIconsResponse() {
  // @@protoc_insertion_point(destructor:bgs.protocol.resources.v1.GetTitleIconsResponse)
  SharedDtor();
}

// 0x0000000141224EF0
bgs::protocol::resources::v1::GetTitleIconsResponse* bgs::protocol::resources::v1::GetTitleIconsResponse::New() const {
  return new GetTitleIconsResponse;
}
