// bgs::protocol::whisper::v1::GetWhisperMessagesResponse::~GetWhisperMessagesResponse, as protoc wrote it in whisper_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/whisper_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::whisper::v1::GetWhisperMessagesResponse::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::whisper::v1::GetWhisperMessagesResponse::~GetWhisperMessagesResponse() {
  // @@protoc_insertion_point(destructor:bgs.protocol.whisper.v1.GetWhisperMessagesResponse)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::whisper::v1::GetWhisperMessagesResponse::GetWhisperMessagesResponse() {}

// 0x000000014125CA70 thunk vdtor:bgs::protocol::whisper::v1::GetWhisperMessagesResponse
