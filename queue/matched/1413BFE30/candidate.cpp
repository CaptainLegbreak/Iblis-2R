// A protobuf 2.6.1 lite message's ByteSize (unknown fields kept as a string)
// as protoc 2.6.1 writes it (drafted from its own code from the sizes the original gives each field).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/wire_format_ltcg.h"

class Message_1413BF650 : public ::google::protobuf::MessageLite
{
public:
    int ByteSize() const;   // 0x00000001413BF650
};

namespace google {
namespace protobuf {
namespace internal {
template <>
__forceinline int WireFormatLite::MessageSizeNoVirtual<Message_1413BF650>(const Message_1413BF650& value) {
  return LengthDelimitedSize(value.Message_1413BF650::ByteSize());
}
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1413BFE30 : public ::google::protobuf::MessageLite
{
public:
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_1413BF650& field_38(const Message_1413BFE30* default_instance) const {
      return field_38_ != NULL ? *field_38_ : *default_instance->field_38_;
    }
    inline bool has_field_40() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const Message_1413BF650& field_40(const Message_1413BFE30* default_instance) const {
      return field_40_ != NULL ? *field_40_ : *default_instance->field_40_;
    }
    inline const ::google::protobuf::string& unknown_fields() const { return _unknown_fields_; }
    static Message_1413BFE30* default_instance_;   // 0x0000000141E10618
    int ByteSize() const;
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_1413BF650* field_38_;   // 0x38
    Message_1413BF650* field_40_;   // 0x40
};

// 0x00000001413BFE30
int Message_1413BFE30::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // read once for the group, as the image does (LTCG)
    const Message_1413BFE30* default_instance = default_instance_;
    // optional .Message_1413BF650
    if (has_field_38()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_38(default_instance));
    }

    // optional .Message_1413BF650
    if (has_field_40()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_40(default_instance));
    }

  }
  total_size += unknown_fields().size();

  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}
