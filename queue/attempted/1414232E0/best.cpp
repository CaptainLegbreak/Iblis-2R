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

class Message_141424510 : public ::google::protobuf::MessageLite
{
public:
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_141424510>(const Message_141424510& value);   // 0x0000000141424510
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1413F6E80 : public ::google::protobuf::MessageLite
{
public:
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_1413F6E80>(const Message_1413F6E80& value);   // 0x00000001413F6E80
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1414232E0 : public ::google::protobuf::MessageLite
{
public:
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint32 field_38() const { return field_38_; }
    inline bool has_field_3c() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint32 field_3c() const { return field_3c_; }
    inline bool has_field_40() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const ::google::protobuf::string& field_40() const { return *field_40_; }
    inline bool has_bit3() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline bool has_field_48() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline const ::google::protobuf::string& field_48() const { return *field_48_; }
    inline int field_50_size() const { return field_50_.size(); }
    inline const Message_141424510& field_50(int index) const { return field_50_.Get(index); }
    inline int field_68_size() const { return field_68_.size(); }
    inline const Message_1413F6E80& field_68(int index) const { return field_68_.Get(index); }
    inline const ::google::protobuf::string& unknown_fields() const { return _unknown_fields_; }
    int ByteSize() const;
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::uint32 field_38_;   // 0x38
    ::google::protobuf::uint32 field_3c_;   // 0x3C
    ::google::protobuf::string* field_40_;   // 0x40
    ::google::protobuf::string* field_48_;   // 0x48
    ::google::protobuf::RepeatedPtrField< Message_141424510 > field_50_;   // 0x50
    ::google::protobuf::RepeatedPtrField< Message_1413F6E80 > field_68_;   // 0x68
};

// 0x00000001414232E0
int Message_1414232E0::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional uint32
    if (has_field_38()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_38());
    }

    // optional uint32
    if (has_field_3c()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_3c());
    }

    // optional string
    if (has_field_40()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_40());
    }

    // optional bool
    if (has_bit3()) {
      total_size += 1 + 1;
    }

    // optional string
    if (has_field_48()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_48());
    }

  }
  // repeated .Message_141424510
  total_size += 1 * this->field_50_size();
  for (int i = 0; i < this->field_50_size(); i++) {
    total_size += ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_50(i));
  }

  // repeated .Message_1413F6E80
  total_size += 1 * this->field_68_size();
  for (int i = 0; i < this->field_68_size(); i++) {
    total_size += ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_68(i));
  }

  total_size += unknown_fields().size();

  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}
