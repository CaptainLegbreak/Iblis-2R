#pragma once
namespace google {
namespace protobuf {
namespace internal {

template <>
bool WireFormatLite::ReadMessageNoVirtual< ::Blizzard::Telemetry::Fenway::Client::CpuDetails>(io::CodedInputStream* input_arg, ::Blizzard::Telemetry::Fenway::Client::CpuDetails* value);   // 0x0000000140716E00
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::Blizzard::Telemetry::Fenway::Client::GameContext>(io::CodedInputStream* input_arg, ::Blizzard::Telemetry::Fenway::Client::GameContext* value);   // 0x0000000140724C10
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::Blizzard::Telemetry::Fenway::Client::GpuDetails>(io::CodedInputStream* input_arg, ::Blizzard::Telemetry::Fenway::Client::GpuDetails* value);   // 0x0000000140716F20
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::Blizzard::Telemetry::Fenway::Client::MemoryDetails>(io::CodedInputStream* input_arg, ::Blizzard::Telemetry::Fenway::Client::MemoryDetails* value);   // 0x0000000140717040
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::CpuDetails>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::CpuDetails& value, uint8* target);   // 0x0000000140717C70
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::GameContext>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::GameContext& value, uint8* target);   // 0x00000001407252D0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::GpuDetails>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::GpuDetails& value, uint8* target);   // 0x0000000140717D90
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::GraphicsSettings>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::GraphicsSettings& value, uint8* target);   // 0x0000000140718340
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::MemoryDetails>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::MemoryDetails& value, uint8* target);   // 0x0000000140717ED0

}  // namespace internal
}  // namespace protobuf
}  // namespace google
