// A protobuf 2.6 generated message's ByteSize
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

class Object_140748C30 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x0000000140749520
};

class Message_1407408A0 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x00000001407408A0
};

class Message_140734E60 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x0000000140734E60
    // iblis: differs this is the message's ByteSize (slot 8 of its vtable), sized here by a direct call
};

namespace google {
namespace protobuf {
namespace internal {
template <>
__forceinline int WireFormatLite::MessageSizeNoVirtual<Message_140734E60>(const Message_140734E60& value) {
  return LengthDelimitedSize(value.Message_140734E60::ByteSize());
}
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1407372F0 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Object_140748C30& field_18(const Message_1407372F0* default_instance) const {
      return field_18_ != NULL ? *field_18_ : *default_instance->field_18_;
    }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const Message_1407408A0& field_20(const Message_1407372F0* default_instance) const {
      return field_20_ != NULL ? *field_20_ : *default_instance->field_20_;
    }
    inline bool has_field_40() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline const Message_140734E60& field_40(const Message_1407372F0* default_instance) const {
      return field_40_ != NULL ? *field_40_ : *default_instance->field_40_;
    }
    inline int field_28_size() const { return field_28_.size(); }
    inline const Message_140734E60& field_28(int index) const { return field_28_.Get(index); }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_1407372F0* default_instance_;   // 0x0000000141DDCDD8
    int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Object_140748C30* field_18_;   // 0x18
    Message_1407408A0* field_20_;   // 0x20
    ::google::protobuf::RepeatedPtrField< Message_140734E60 > field_28_;   // 0x28
    Message_140734E60* field_40_;   // 0x40
};

// 0x00000001407372F0
int Message_1407372F0::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // read once for the group, as the image does (LTCG)
    const Message_1407372F0* default_instance = default_instance_;
    // optional .Object_140748C30
    if (has_field_18()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_18(default_instance));
    }

    // optional .Message_1407408A0
    if (has_field_20()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_20(default_instance));
    }

    // optional .Message_140734E60
    if (has_field_40()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_40(default_instance));
    }

  }
  // repeated .Message_140734E60
  total_size += 1 * this->field_28_size();
  for (int i = 0; i < this->field_28_size(); i++) {
    total_size += ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_28(i));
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
