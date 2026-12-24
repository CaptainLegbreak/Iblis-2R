// WireFormatLite::WriteMessageNoVirtualToArray<Blizzard::Telemetry::Fenway::Client::GraphicsSettings>, from google/protobuf/wire_format_lite_inl.h
#include "settings_game_graphics.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

// 0x00000001406A8640
template <> uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::GraphicsSettings>(
    int field_number, const ::Blizzard::Telemetry::Fenway::Client::GraphicsSettings& value,
    uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(
    value.::Blizzard::Telemetry::Fenway::Client::GraphicsSettings::GetCachedSize(), target);
  return value.::Blizzard::Telemetry::Fenway::Client::GraphicsSettings
      ::SerializeWithCachedSizesToArray(target);
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
