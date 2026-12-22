// bgs::protocol::whisper::v1::SendWhisperResponse::New, as protoc wrote it in whisper_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/whisper_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace whisper {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static SendWhisperResponse* SendWhisperResponse_default_instance_;   // 0x0000000141E10178
}  // namespace v1
}  // namespace whisper
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::whisper::v1::SendWhisperResponse::SharedCtor() {
  _cached_size_ = 0;
  whisper_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::whisper::v1::SendWhisperResponse::SendWhisperResponse()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.whisper.v1.SendWhisperResponse)
}

IBLIS_SHDTOR void bgs::protocol::whisper::v1::SendWhisperResponse::SharedDtor() {
  if (this != SendWhisperResponse_default_instance_) {
    delete whisper_;
  }
}

IBLIS_DTOR bgs::protocol::whisper::v1::SendWhisperResponse::~SendWhisperResponse() {
  // @@protoc_insertion_point(destructor:bgs.protocol.whisper.v1.SendWhisperResponse)
  SharedDtor();
}

// 0x000000014125A7B0
bgs::protocol::whisper::v1::SendWhisperResponse* bgs::protocol::whisper::v1::SendWhisperResponse::New() const {
  return new SendWhisperResponse;
}
