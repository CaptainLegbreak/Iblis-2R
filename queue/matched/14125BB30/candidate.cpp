// bgs::protocol::whisper::v1::AdvanceClearTimeRequest::New, as protoc wrote it in whisper_service.pb.cc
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
static AdvanceClearTimeRequest* AdvanceClearTimeRequest_default_instance_;   // 0x0000000141E10188
}  // namespace v1
}  // namespace whisper
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::whisper::v1::AdvanceClearTimeRequest::SharedCtor() {
  _cached_size_ = 0;
  agent_id_ = NULL;
  target_id_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::whisper::v1::AdvanceClearTimeRequest::AdvanceClearTimeRequest()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.whisper.v1.AdvanceClearTimeRequest)
}

IBLIS_SHDTOR void bgs::protocol::whisper::v1::AdvanceClearTimeRequest::SharedDtor() {
  if (this != AdvanceClearTimeRequest_default_instance_) {
    delete agent_id_;
    delete target_id_;
  }
}

IBLIS_DTOR bgs::protocol::whisper::v1::AdvanceClearTimeRequest::~AdvanceClearTimeRequest() {
  // @@protoc_insertion_point(destructor:bgs.protocol.whisper.v1.AdvanceClearTimeRequest)
  SharedDtor();
}

// 0x000000014125BB30
bgs::protocol::whisper::v1::AdvanceClearTimeRequest* bgs::protocol::whisper::v1::AdvanceClearTimeRequest::New() const {
  return new AdvanceClearTimeRequest;
}
