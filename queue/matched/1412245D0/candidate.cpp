// bgs::protocol::resources::v1::GetTitleIconsRequest::New, as protoc wrote it in resource_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_DTOR __declspec(noinline)
#include "bgs/low/pb/client/resource_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::resources::v1::GetTitleIconsRequest::SharedCtor() {
  _cached_size_ = 0;
  usage_ = 0u;
  version_ = 0u;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::resources::v1::GetTitleIconsRequest::GetTitleIconsRequest()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.resources.v1.GetTitleIconsRequest)
}

// 0x00000001412245D0
bgs::protocol::resources::v1::GetTitleIconsRequest* bgs::protocol::resources::v1::GetTitleIconsRequest::New() const {
  return new GetTitleIconsRequest;
}
