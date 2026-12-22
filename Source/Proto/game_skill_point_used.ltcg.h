#pragma once
namespace google {
namespace protobuf {
namespace internal {

template <>
int WireFormatLite::MessageSizeNoVirtual< ::Blizzard::Telemetry::Fenway::Client::Skill>(const ::Blizzard::Telemetry::Fenway::Client::Skill& value);   // 0x000000014075AC60
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::Blizzard::Telemetry::Fenway::Client::CharacterDetails>(io::CodedInputStream* input_arg, ::Blizzard::Telemetry::Fenway::Client::CharacterDetails* value);   // 0x0000000140724AF0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::Blizzard::Telemetry::Fenway::Client::GameContext>(io::CodedInputStream* input_arg, ::Blizzard::Telemetry::Fenway::Client::GameContext* value);   // 0x0000000140724C10
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::Blizzard::Telemetry::Fenway::Client::Skill>(io::CodedInputStream* input_arg, ::Blizzard::Telemetry::Fenway::Client::Skill* value);   // 0x000000014075AA30
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::Blizzard::Telemetry::Fenway::Client::UserData>(io::CodedInputStream* input_arg, ::Blizzard::Telemetry::Fenway::Client::UserData* value);   // 0x00000001407130C0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::CharacterDetails>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::CharacterDetails& value, uint8* target);   // 0x00000001407251B0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::GameContext>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::GameContext& value, uint8* target);   // 0x00000001407252D0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::InventoryState>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::InventoryState& value, uint8* target);   // 0x0000000140724F20
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::Skill>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::Skill& value, uint8* target);   // 0x000000014075AB50
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::SkillState>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::SkillState& value, uint8* target);   // 0x0000000140725090
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::StatEntry>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::StatEntry& value, uint8* target);   // 0x0000000140724E40
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::UserData>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::UserData& value, uint8* target);   // 0x00000001407131E0

}  // namespace internal
}  // namespace protobuf
}  // namespace google
