// WireFormatLite::MessageSizeNoVirtual<Blizzard::Telemetry::Fenway::Client::SkillState>, from google/protobuf/wire_format_lite_inl.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "common_skill_state.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "common_skill_state.ltcg.h"

__forceinline int Blizzard::Telemetry::Fenway::Client::SkillState::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional uint64 skill_points_used = 1;
    if (has_skill_points_used()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->skill_points_used());
    }

    // optional uint64 skill_points_available = 2;
    if (has_skill_points_available()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->skill_points_available());
    }

  }
  // repeated .Blizzard.Telemetry.Fenway.Client.Skill skills = 3;
  total_size += 1 * this->skills_size();
  for (int i = 0; i < this->skills_size(); i++) {
    total_size +=
      ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
        this->skills(i));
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

namespace google {
namespace protobuf {
namespace internal {

// 0x00000001407254D0
template <> int WireFormatLite::MessageSizeNoVirtual< ::Blizzard::Telemetry::Fenway::Client::SkillState>(
    const ::Blizzard::Telemetry::Fenway::Client::SkillState& value) {
  return LengthDelimitedSize(
      value.::Blizzard::Telemetry::Fenway::Client::SkillState::ByteSize());
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
