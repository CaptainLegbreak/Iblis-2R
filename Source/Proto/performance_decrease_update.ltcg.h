#pragma once
namespace google {
namespace protobuf {
namespace internal {

template <>
bool WireFormatLite::ReadMessageNoVirtual< ::Blizzard::Telemetry::Fenway::Client::CpuDetails>(io::CodedInputStream* input_arg, ::Blizzard::Telemetry::Fenway::Client::CpuDetails* value);   // 0x00000001406A7100
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::Blizzard::Telemetry::Fenway::Client::GameContext>(io::CodedInputStream* input_arg, ::Blizzard::Telemetry::Fenway::Client::GameContext* value);   // 0x00000001406B4F10
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::Blizzard::Telemetry::Fenway::Client::GpuDetails>(io::CodedInputStream* input_arg, ::Blizzard::Telemetry::Fenway::Client::GpuDetails* value);   // 0x00000001406A7220
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::Blizzard::Telemetry::Fenway::Client::MemoryDetails>(io::CodedInputStream* input_arg, ::Blizzard::Telemetry::Fenway::Client::MemoryDetails* value);   // 0x00000001406A7340
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::CpuDetails>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::CpuDetails& value, uint8* target);   // 0x00000001406A7F70
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::GameContext>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::GameContext& value, uint8* target);   // 0x00000001406B55D0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::GpuDetails>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::GpuDetails& value, uint8* target);   // 0x00000001406A8090
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::GraphicsSettings>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::GraphicsSettings& value, uint8* target);   // 0x00000001406A8640
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::MemoryDetails>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::MemoryDetails& value, uint8* target);   // 0x00000001406A81D0

}  // namespace internal
}  // namespace protobuf
}  // namespace google
