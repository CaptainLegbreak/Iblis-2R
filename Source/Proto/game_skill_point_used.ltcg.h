#pragma once
namespace google {
namespace protobuf {
namespace internal {

template <>
int WireFormatLite::MessageSizeNoVirtual< ::Blizzard::Telemetry::Fenway::Client::Skill>(const ::Blizzard::Telemetry::Fenway::Client::Skill& value);   // 0x00000001406EAF60
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::Blizzard::Telemetry::Fenway::Client::CharacterDetails>(io::CodedInputStream* input_arg, ::Blizzard::Telemetry::Fenway::Client::CharacterDetails* value);   // 0x00000001406B4DF0
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::Blizzard::Telemetry::Fenway::Client::GameContext>(io::CodedInputStream* input_arg, ::Blizzard::Telemetry::Fenway::Client::GameContext* value);   // 0x00000001406B4F10
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::Blizzard::Telemetry::Fenway::Client::Skill>(io::CodedInputStream* input_arg, ::Blizzard::Telemetry::Fenway::Client::Skill* value);   // 0x00000001406EAD30
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::Blizzard::Telemetry::Fenway::Client::UserData>(io::CodedInputStream* input_arg, ::Blizzard::Telemetry::Fenway::Client::UserData* value);   // 0x00000001406A33C0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::CharacterDetails>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::CharacterDetails& value, uint8* target);   // 0x00000001406B54B0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::GameContext>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::GameContext& value, uint8* target);   // 0x00000001406B55D0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::InventoryState>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::InventoryState& value, uint8* target);   // 0x00000001406B5220
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::Skill>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::Skill& value, uint8* target);   // 0x00000001406EAE50
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::SkillState>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::SkillState& value, uint8* target);   // 0x00000001406B5390
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::StatEntry>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::StatEntry& value, uint8* target);   // 0x00000001406B5140
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::UserData>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::UserData& value, uint8* target);   // 0x00000001406A34E0

}  // namespace internal
}  // namespace protobuf
}  // namespace google
