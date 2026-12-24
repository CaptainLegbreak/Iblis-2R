// WireFormatLite::MessageSizeNoVirtual for a protobuf 2.6 generated message, out of line, with its ByteSize inlined
// as protoc 2.6.1 writes it (drafted by tools/pbdecode.py from the sizes the original gives each field).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_ltcg.h"

class Message_141109CA0 : public ::google::protobuf::Message
{
public:
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_141109CA0>(const Message_141109CA0& value);   // 0x0000000141109CA0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_14113E1D0 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_141109CA0& field_18() const {
      return field_18_ != NULL ? *field_18_ : *default_instance_->field_18_;
    }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::string& field_20() const { return *field_20_; }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline ::google::protobuf::uint64 field_28() const { return field_28_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_14113E1D0* default_instance_;   // 0x0000000141D21240
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_141109CA0* field_18_;   // 0x18
    ::google::protobuf::string* field_20_;   // 0x20
    ::google::protobuf::uint64 field_28_;   // 0x28
};

__forceinline int Message_14113E1D0::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional .Message_141109CA0
    if (has_field_18()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_18());
    }

    // optional string
    if (has_field_20()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_20());
    }

    // optional uint64
    if (has_field_28()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field_28());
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

template <>
// 0x000000014113E1D0
int WireFormatLite::MessageSizeNoVirtual<Message_14113E1D0>(const Message_14113E1D0& value)
{
  return LengthDelimitedSize(value.Message_14113E1D0::ByteSize());
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
