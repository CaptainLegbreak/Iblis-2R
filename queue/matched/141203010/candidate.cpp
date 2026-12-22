// bgs::protocol::whisper::v1::Whisper::~Whisper, as protoc wrote it in whisper_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/whisper_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace whisper {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static Whisper* Whisper_default_instance_;   // 0x0000000141E0FE40
}  // namespace v1
}  // namespace whisper
}  // namespace protocol
}  // namespace bgs

IBLIS_SHDTOR void bgs::protocol::whisper::v1::Whisper::SharedDtor() {
  if (content_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete content_;
  }
  if (this != Whisper_default_instance_) {
    delete sender_id_;
    delete recipient_id_;
    delete message_id_;
  }
}

IBLIS_DTOR bgs::protocol::whisper::v1::Whisper::~Whisper() {
  // @@protoc_insertion_point(destructor:bgs.protocol.whisper.v1.Whisper)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::whisper::v1::Whisper::Whisper() {}

// 0x0000000141203010 thunk vdtor:bgs::protocol::whisper::v1::Whisper
