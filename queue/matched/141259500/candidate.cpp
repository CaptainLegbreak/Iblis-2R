// bgs::protocol::whisper::v1::SubscribeResponse::ByteSize, as protoc wrote it in whisper_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/whisper_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141259500
int bgs::protocol::whisper::v1::SubscribeResponse::ByteSize() const {
  int total_size = 0;

  // repeated .bgs.protocol.whisper.v1.WhisperView view = 1;
  total_size += 1 * this->view_size();
  for (int i = 0; i < this->view_size(); i++) {
    total_size +=
      ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
        this->view(i));
  }

  if (!unknown_fields().empty()) {
    total_size +=
      ::google::protobuf::internal::WireFormat::ComputeUnknownFieldsSize(
        unknown_fields());
  }
  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}
