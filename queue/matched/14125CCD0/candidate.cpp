// bgs::protocol::whisper::v1::GetWhisperMessagesResponse::SerializeWithCachedSizesToArray, as protoc wrote it in whisper_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/whisper_service.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/whisper_service.ltcg.h"

// 0x000000014125CCD0
::google::protobuf::uint8* bgs::protocol::whisper::v1::GetWhisperMessagesResponse::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.whisper.v1.GetWhisperMessagesResponse)
  // repeated .bgs.protocol.whisper.v1.Whisper whisper = 1;
  for (int i = 0; i < this->whisper_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        1, this->whisper(i), target);
  }

  // optional uint64 continuation = 2;
  if (has_continuation()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(2, this->continuation(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.whisper.v1.GetWhisperMessagesResponse)
  return target;
}
