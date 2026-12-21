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

class Message_1411ADC60 : public ::google::protobuf::Message
{
public:
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_1411ADC60>(const Message_1411ADC60& value);   // 0x00000001411ADC60
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1411AD2E0 : public ::google::protobuf::Message
{
public:
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_1411AD2E0>(const Message_1411AD2E0& value);   // 0x00000001411AD2E0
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

class Message_1411ADD70 : public ::google::protobuf::Message
{
public:
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_1411ADD70>(const Message_1411ADD70& value);   // 0x00000001411ADD70
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1411A74D0 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_1411ADC60& field_18() const {
      return field_18_ != NULL ? *field_18_ : *default_instance_->field_18_;
    }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const Message_1411AD2E0& field_20() const {
      return field_20_ != NULL ? *field_20_ : *default_instance_->field_20_;
    }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const ::google::protobuf::string& field_28() const { return *field_28_; }
    inline bool has_field_48() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::int32 field_48() const { return field_48_; }
    inline bool has_field_4c() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline ::google::protobuf::uint32 field_4c() const { return field_4c_; }
    inline int field_30_size() const { return field_30_.size(); }
    inline const Message_1411ACCC0& field_30(int index) const { return field_30_.Get(index); }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_1411A74D0* default_instance_;   // 0x0000000141E0F9C0
    int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_1411ADC60* field_18_;   // 0x18
    Message_1411AD2E0* field_20_;   // 0x20
    ::google::protobuf::string* field_28_;   // 0x28
    ::google::protobuf::RepeatedPtrField< Message_1411ACCC0 > field_30_;   // 0x30
    ::google::protobuf::int32 field_48_;   // 0x48
    ::google::protobuf::uint32 field_4c_;   // 0x4C
    union { Message_1411ADD70* case110_; } union_50_;   // 0x50
    ::google::protobuf::uint32 union_50_case_;   // 0x58
};

// 0x00000001411A74D0
int Message_1411A74D0::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional .Message_1411ADC60
    if (has_field_18()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_18());
    }

    // optional .Message_1411AD2E0
    if (has_field_20()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_20());
    }

    // optional string
    if (has_field_28()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_28());
    }

    // optional int32
    if (has_field_48()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field_48());
    }

    // optional uint32
    if (has_field_4c()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_4c());
    }

  }
  // repeated .Message_1411ACCC0
  total_size += 1 * this->field_30_size();
  for (int i = 0; i < this->field_30_size(); i++) {
    total_size += ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_30(i));
  }

  switch (static_cast<int>(union_50_case_)) {
    // optional Message_1411ADD70 = 110;
    case 110: {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          *union_50_.case110_);
      break;
    }
    case 0: {
      break;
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
