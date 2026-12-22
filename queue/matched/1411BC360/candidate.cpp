// bgs::protocol::session::v1::GetSessionStateResponse::New, as protoc wrote it in session_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_DTOR __declspec(noinline)
#include "bgs/low/pb/client/session_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::session::v1::GetSessionStateResponse::SharedCtor() {
  _cached_size_ = 0;
  handle_ = NULL;
  session_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::session::v1::GetSessionStateResponse::GetSessionStateResponse()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.session.v1.GetSessionStateResponse)
}

// 0x00000001411BC360
bgs::protocol::session::v1::GetSessionStateResponse* bgs::protocol::session::v1::GetSessionStateResponse::New() const {
  return new GetSessionStateResponse;
}
