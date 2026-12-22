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

class Message_1411AD3C0 : public ::google::protobuf::Message
{
public:
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_1411AD3C0>(const Message_1411AD3C0& value);   // 0x00000001411AD3C0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1412BAA20 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_1411AD2E0& field_18() const {
      return field_18_ != NULL ? *field_18_ : *default_instance_->field_18_;
    }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::string& field_20() const { return *field_20_; }
    inline bool has_field_60() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline ::google::protobuf::int32 field_60() const { return field_60_; }
    inline bool has_field_58() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline const ::google::protobuf::string& field_58() const { return *field_58_; }
    inline int field_28_size() const { return field_28_.size(); }
    inline const Message_1411ACCC0& field_28(int index) const { return field_28_.Get(index); }
    inline int field_40_size() const { return field_40_.size(); }
    inline const Message_1411AD3C0& field_40(int index) const { return field_40_.Get(index); }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_1412BAA20* default_instance_;   // 0x0000000141E10518
    int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_1411AD2E0* field_18_;   // 0x18
    ::google::protobuf::string* field_20_;   // 0x20
    ::google::protobuf::RepeatedPtrField< Message_1411ACCC0 > field_28_;   // 0x28
    ::google::protobuf::RepeatedPtrField< Message_1411AD3C0 > field_40_;   // 0x40
    ::google::protobuf::string* field_58_;   // 0x58
    ::google::protobuf::int32 field_60_;   // 0x60
};

// 0x00000001412BAA20
int Message_1412BAA20::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional .Message_1411AD2E0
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

    // optional int32
    if (has_field_60()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field_60());
    }

    // optional string
    if (has_field_58()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_58());
    }

  }
  // repeated .Message_1411ACCC0
  total_size += 1 * this->field_28_size();
  for (int i = 0; i < this->field_28_size(); i++) {
    total_size += ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_28(i));
  }

  // repeated .Message_1411AD3C0
  total_size += 1 * this->field_40_size();
  for (int i = 0; i < this->field_40_size(); i++) {
    total_size += ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_40(i));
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
