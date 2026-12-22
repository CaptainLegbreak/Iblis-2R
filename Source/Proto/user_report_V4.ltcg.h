#pragma once
namespace google {
namespace protobuf {
namespace internal {

template <>
bool WireFormatLite::ReadMessageNoVirtual< ::Blizzard::Telemetry::Fenway::Client::CharacterDetails>(io::CodedInputStream* input_arg, ::Blizzard::Telemetry::Fenway::Client::CharacterDetails* value);   // 0x0000000140724AF0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::Blizzard::Telemetry::Fenway::Client::CpuDetails>(io::CodedInputStream* input_arg, ::Blizzard::Telemetry::Fenway::Client::CpuDetails* value);   // 0x0000000140716E00
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::Blizzard::Telemetry::Fenway::Client::GameContext>(io::CodedInputStream* input_arg, ::Blizzard::Telemetry::Fenway::Client::GameContext* value);   // 0x0000000140724C10
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::Blizzard::Telemetry::Fenway::Client::GpuDetails>(io::CodedInputStream* input_arg, ::Blizzard::Telemetry::Fenway::Client::GpuDetails* value);   // 0x0000000140716F20
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::Blizzard::Telemetry::Fenway::Client::MemoryDetails>(io::CodedInputStream* input_arg, ::Blizzard::Telemetry::Fenway::Client::MemoryDetails* value);   // 0x0000000140717040
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::Blizzard::Telemetry::Fenway::Client::UserData>(io::CodedInputStream* input_arg, ::Blizzard::Telemetry::Fenway::Client::UserData* value);   // 0x00000001407130C0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::AccessibilitySettings>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::AccessibilitySettings& value, uint8* target);   // 0x0000000140717FA0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::AudioSettings>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::AudioSettings& value, uint8* target);   // 0x00000001407180C0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::AutoMapSettings>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::AutoMapSettings& value, uint8* target);   // 0x0000000140718140
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::CharacterDetails>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::CharacterDetails& value, uint8* target);   // 0x00000001407251B0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::CpuDetails>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::CpuDetails& value, uint8* target);   // 0x0000000140717C70
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::GameContext>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::GameContext& value, uint8* target);   // 0x00000001407252D0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::GameplaySettings>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::GameplaySettings& value, uint8* target);   // 0x00000001407181C0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::GpuDetails>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::GpuDetails& value, uint8* target);   // 0x0000000140717D90
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::GraphicsSettings>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::GraphicsSettings& value, uint8* target);   // 0x0000000140718340
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::MemoryDetails>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::MemoryDetails& value, uint8* target);   // 0x0000000140717ED0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::SkillState>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::SkillState& value, uint8* target);   // 0x0000000140725090
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::StatEntry>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::StatEntry& value, uint8* target);   // 0x0000000140724E40
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::UISettings>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::UISettings& value, uint8* target);   // 0x00000001407184C0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::UserData>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::UserData& value, uint8* target);   // 0x00000001407131E0

}  // namespace internal
}  // namespace protobuf
}  // namespace google
