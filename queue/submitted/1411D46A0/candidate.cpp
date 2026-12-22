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

class Message_1411D8970 : public ::google::protobuf::Message
{
public:
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_1411D8970>(const Message_1411D8970& value);   // 0x00000001411D8970
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1411ACCC0 : public ::google::protobuf::Message
{
public:
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_1411ACCC0>(const Message_1411ACCC0& value);   // 0x00000001411ACCC0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1411D46A0 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint64 field_18() const { return field_18_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const Message_1411D8970& field_20(const Message_1411D46A0* default_instance) const {
      return field_20_ != NULL ? *field_20_ : *default_instance->field_20_;
    }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const Message_1411D8970& field_28(const Message_1411D46A0* default_instance) const {
      return field_28_ != NULL ? *field_28_ : *default_instance->field_28_;
    }
    inline bool has_field_30() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::uint32 field_30() const { return field_30_; }
    inline bool has_bit4() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline bool has_field_50() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline ::google::protobuf::uint64 field_50() const { return field_50_; }
    inline bool has_field_58() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline ::google::protobuf::uint64 field_58() const { return field_58_; }
    inline int field_38_size() const { return field_38_.size(); }
    inline const Message_1411ACCC0& field_38(int index) const { return field_38_.Get(index); }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_1411D46A0* default_instance_;   // 0x0000000141E0FBF0
    int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::uint64 field_18_;   // 0x18
    Message_1411D8970* field_20_;   // 0x20
    Message_1411D8970* field_28_;   // 0x28
    ::google::protobuf::uint32 field_30_;   // 0x30
    ::google::protobuf::RepeatedPtrField< Message_1411ACCC0 > field_38_;   // 0x38
    ::google::protobuf::uint64 field_50_;   // 0x50
    ::google::protobuf::uint64 field_58_;   // 0x58
};

// 0x00000001411D46A0
int Message_1411D46A0::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional uint64
    if (has_field_18()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field_18());
    }

    // read once for the group, as the image does (LTCG)
    const Message_1411D46A0* default_instance = default_instance_;
    // optional .Message_1411D8970
    if (has_field_20()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_20(default_instance));
    }

    // optional .Message_1411D8970
    if (has_field_28()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_28(default_instance));
    }

    // optional uint32
    if (has_field_30()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_30());
    }

    // optional fixed32
    if (has_bit4()) {
      total_size += 1 + 4;
    }

    // optional uint64
    if (has_field_50()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field_50());
    }

    // optional uint64
    if (has_field_58()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field_58());
    }

  }
  // repeated .Message_1411ACCC0
  total_size += 1 * this->field_38_size();
  for (int i = 0; i < this->field_38_size(); i++) {
    total_size += ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_38(i));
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
