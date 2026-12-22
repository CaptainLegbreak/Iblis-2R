// WireFormatLite::MessageSizeNoVirtual for a protobuf 2.6 generated message, out of line, with its ByteSize inlined
// as protoc 2.6.1 writes it (drafted from its own code from the sizes the original gives each field).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/wire_format_ltcg.h"

// WireFormatLite::StringSize, which our inliner would leave a call where the image has it inlined
static __forceinline int StringSizeInline(const ::google::protobuf::string& value) {
  return ::google::protobuf::io::CodedOutputStream::VarintSize32(value.size()) + value.size();
}

class Message_141514270 : public ::google::protobuf::MessageLite
{
public:
    int ByteSize() const;   // 0x0000000141514270
    // iblis: differs this is the message's ByteSize (slot 8 of its vtable), sized here by a direct call
};

namespace google {
namespace protobuf {
namespace internal {
template <>
__forceinline int WireFormatLite::MessageSizeNoVirtual<Message_141514270>(const Message_141514270& value) {
  return LengthDelimitedSize(value.Message_141514270::ByteSize());
}
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_14151A110 : public ::google::protobuf::MessageLite
{
public:
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field_38() const { return *field_38_; }
    inline bool has_field_40() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::string& field_40() const { return *field_40_; }
    inline bool has_field_48() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const Message_141514270& field_48() const {
      return field_48_ != NULL ? *field_48_ : *default_instance_->field_48_;
    }
    inline const ::google::protobuf::string& unknown_fields() const { return _unknown_fields_; }
    static Message_14151A110* default_instance_;   // 0x0000000141E11310
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field_38_;   // 0x38
    ::google::protobuf::string* field_40_;   // 0x40
    Message_141514270* field_48_;   // 0x48
};

__forceinline int Message_14151A110::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional string
    if (has_field_38()) {
      total_size += 1 +
        StringSizeInline(
          this->field_38());
    }

    // optional string
    if (has_field_40()) {
      total_size += 1 +
        StringSizeInline(
          this->field_40());
    }

    // optional .Message_141514270
    if (has_field_48()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_48());
    }

  }
  total_size += unknown_fields().size();

  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}

namespace google {
namespace protobuf {
namespace internal {

template <>
// 0x000000014151A110
int WireFormatLite::MessageSizeNoVirtual<Message_14151A110>(const Message_14151A110& value)
{
  return LengthDelimitedSize(value.Message_14151A110::ByteSize());
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
