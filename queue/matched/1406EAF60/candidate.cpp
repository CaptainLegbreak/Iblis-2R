// WireFormatLite::MessageSizeNoVirtual<Blizzard::Telemetry::Fenway::Client::Skill>, from google/protobuf/wire_format_lite_inl.h
#include "common_skill_state.pb.h"
#include "google/protobuf/generated_ltcg.h"

__forceinline int Blizzard::Telemetry::Fenway::Client::Skill::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional int32 skill_type = 1;
    if (has_skill_type()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->skill_type());
    }

    // optional int64 skill_level = 2;
    if (has_skill_level()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int64Size(
          this->skill_level());
    }

    // optional string skill_name = 3;
    if (has_skill_name()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->skill_name());
    }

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

// 0x00000001406EAF60
template <> int WireFormatLite::MessageSizeNoVirtual< ::Blizzard::Telemetry::Fenway::Client::Skill>(
    const ::Blizzard::Telemetry::Fenway::Client::Skill& value) {
  return LengthDelimitedSize(
      value.::Blizzard::Telemetry::Fenway::Client::Skill::ByteSize());
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
