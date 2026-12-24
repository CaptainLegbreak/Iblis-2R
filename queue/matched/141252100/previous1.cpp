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

class Message_1411C25D0 : public ::google::protobuf::Message
{
public:
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_1411C25D0>(const Message_1411C25D0& value);   // 0x00000001411C25D0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_141253910 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x0000000141253910
};

class Message_141252100 : public ::google::protobuf::Message
{
public:
    inline bool has_field_30() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const Message_1411C25D0& field_30() const {
      return field_30_ != NULL ? *field_30_ : *default_instance_->field_30_;
    }
    inline bool has_bit2() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline int field_18_size() const { return field_18_.size(); }
    inline const Message_141253910& field_18(int index) const { return field_18_.Get(index); }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_141252100* default_instance_;   // 0x0000000141E10140
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::RepeatedPtrField< Message_141253910 > field_18_;   // 0x18
    Message_1411C25D0* field_30_;   // 0x30
};

__forceinline int Message_141252100::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[1 / 32] & (0xffu << (1 % 32))) {
    // optional .Message_1411C25D0
    if (has_field_30()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_30());
    }

    // optional bool
    if (has_bit2()) {
      total_size += 1 + 1;
    }

  }
  // repeated .Message_141253910
  total_size += 1 * this->field_18_size();
  for (int i = 0; i < this->field_18_size(); i++) {
    total_size += ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_18(i));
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
// 0x0000000141252100
int WireFormatLite::MessageSizeNoVirtual<Message_141252100>(const Message_141252100& value)
{
  return LengthDelimitedSize(value.Message_141252100::ByteSize());
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
