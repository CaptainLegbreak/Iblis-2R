// bgs::protocol::whisper::v1::SendWhisperResponse::~SendWhisperResponse, as protoc wrote it in whisper_service.pb.cc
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

IBLIS_SHDTOR void bgs::protocol::whisper::v1::SendWhisperResponse::SharedDtor() {
  if (this != SendWhisperResponse_default_instance_) {
    delete whisper_;
  }
}

IBLIS_DTOR bgs::protocol::whisper::v1::SendWhisperResponse::~SendWhisperResponse() {
  // @@protoc_insertion_point(destructor:bgs.protocol.whisper.v1.SendWhisperResponse)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::whisper::v1::SendWhisperResponse::SendWhisperResponse() {}

// 0x000000014125A720 thunk vdtor:bgs::protocol::whisper::v1::SendWhisperResponse
