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

class Message_1411295A0 : public ::google::protobuf::Message
{
public:
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_1411295A0>(const Message_1411295A0& value);   // 0x00000001411295A0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_141128C20 : public ::google::protobuf::Message
{
public:
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_141128C20>(const Message_141128C20& value);   // 0x0000000141128C20
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1411B4CB0 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x00000001411B4CB0
};

class Message_141128600 : public ::google::protobuf::Message
{
public:
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_141128600>(const Message_141128600& value);   // 0x0000000141128600
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_14111B950 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x000000014111B950
};

class Message_141126360 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x0000000141126360
};

class Message_1411296B0 : public ::google::protobuf::Message
{
public:
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_1411296B0>(const Message_1411296B0& value);   // 0x00000001411296B0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_141121D30 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_1411295A0& field_18() const {
      return field_18_ != NULL ? *field_18_ : *default_instance_->field_18_;
    }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const Message_141128C20& field_20(const Message_141121D30* default_instance) const {
      return field_20_ != NULL ? *field_20_ : *default_instance->field_20_;
    }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const ::google::protobuf::string& field_28() const { return *field_28_; }
    inline bool has_field_80() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::int32 field_80() const { return field_80_; }
    inline bool has_field_78() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline const Message_1411B4CB0& field_78(const Message_141121D30* default_instance) const {
      return field_78_ != NULL ? *field_78_ : *default_instance->field_78_;
    }
    inline int field_30_size() const { return field_30_.size(); }
    inline const Message_141128600& field_30(int index) const { return field_30_.Get(index); }
    inline int field_48_size() const { return field_48_.size(); }
    inline const Message_14111B950& field_48(int index) const { return field_48_.Get(index); }
    inline int field_60_size() const { return field_60_.size(); }
    inline const Message_141126360& field_60(int index) const { return field_60_.Get(index); }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_141121D30* default_instance_;   // 0x0000000141D20770
    int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_1411295A0* field_18_;   // 0x18
    Message_141128C20* field_20_;   // 0x20
    ::google::protobuf::string* field_28_;   // 0x28
    ::google::protobuf::RepeatedPtrField< Message_141128600 > field_30_;   // 0x30
    ::google::protobuf::RepeatedPtrField< Message_14111B950 > field_48_;   // 0x48
    ::google::protobuf::RepeatedPtrField< Message_141126360 > field_60_;   // 0x60
    Message_1411B4CB0* field_78_;   // 0x78
    ::google::protobuf::int32 field_80_;   // 0x80
    union { Message_1411296B0* case110_; } union_88_;   // 0x88
    ::google::protobuf::uint32 union_88_case_;   // 0x90
};

// 0x0000000141121D30
int Message_141121D30::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional .Message_1411295A0
    if (has_field_18()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_18());
    }

    // read once for the group, as the image does (LTCG)
    const Message_141121D30* default_instance = default_instance_;
    // optional .Message_141128C20
    if (has_field_20()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_20(default_instance));
    }

    // optional string
    if (has_field_28()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_28());
    }

    // optional int32
    if (has_field_80()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field_80());
    }

    // optional .Message_1411B4CB0
    if (has_field_78()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_78(default_instance));
    }

  }
  // repeated .Message_141128600
  total_size += 1 * this->field_30_size();
  for (int i = 0; i < this->field_30_size(); i++) {
    total_size += ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_30(i));
  }

  // repeated .Message_14111B950
  total_size += 1 * this->field_48_size();
  for (int i = 0; i < this->field_48_size(); i++) {
    total_size += ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_48(i));
  }

  // repeated .Message_141126360
  total_size += 1 * this->field_60_size();
  for (int i = 0; i < this->field_60_size(); i++) {
    total_size += ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_60(i));
  }

  switch (static_cast<int>(union_88_case_)) {
    // optional Message_1411296B0 = 110;
    case 110: {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          *union_88_.case110_);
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
