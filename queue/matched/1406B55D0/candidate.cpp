// WireFormatLite::WriteMessageNoVirtualToArray<Blizzard::Telemetry::Fenway::Client::GameContext>, from google/protobuf/wire_format_lite_inl.h
#include "common_game_context.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

// 0x00000001406B55D0
template <> uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::GameContext>(
    int field_number, const ::Blizzard::Telemetry::Fenway::Client::GameContext& value,
    uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(
    value.::Blizzard::Telemetry::Fenway::Client::GameContext::GetCachedSize(), target);
  return value.::Blizzard::Telemetry::Fenway::Client::GameContext
      ::SerializeWithCachedSizesToArray(target);
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
