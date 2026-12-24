// WireFormatLite::WriteMessageNoVirtualToArray<Blizzard::Telemetry::Fenway::Client::AutoMapSettings>, from google/protobuf/wire_format_lite_inl.h
#include "settings_game_automap.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

// 0x0000000140718140
template <> uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::AutoMapSettings>(
    int field_number, const ::Blizzard::Telemetry::Fenway::Client::AutoMapSettings& value,
    uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(
    value.::Blizzard::Telemetry::Fenway::Client::AutoMapSettings::GetCachedSize(), target);
  return value.::Blizzard::Telemetry::Fenway::Client::AutoMapSettings
      ::SerializeWithCachedSizesToArray(target);
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
