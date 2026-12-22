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

class Message_1414174D0 : public ::google::protobuf::MessageLite
{
public:
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field_38() const { return *field_38_; }
    inline bool has_field_70() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline const ::google::protobuf::string& field_70() const { return *field_70_; }
    inline int field_40_size() const { return field_40_.size(); }
    inline const Message_1413F6E80& field_40(int index) const { return field_40_.Get(index); }
    inline int field_58_size() const { return field_58_.size(); }
    inline const Message_1413F6E80& field_58(int index) const { return field_58_.Get(index); }
    inline const ::google::protobuf::string& unknown_fields() const { return _unknown_fields_; }
    int ByteSize() const;
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field_38_;   // 0x38
    ::google::protobuf::RepeatedPtrField< Message_1413F6E80 > field_40_;   // 0x40
    ::google::protobuf::RepeatedPtrField< Message_1413F6E80 > field_58_;   // 0x58
    ::google::protobuf::string* field_70_;   // 0x70
};

// 0x00000001414174D0
int Message_1414174D0::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional string
    if (has_field_38()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_38());
    }

    // optional string
    if (has_field_70()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_70());
    }

  }
  // repeated .Message_1413F6E80
  total_size += 1 * this->field_40_size();
  for (int i = 0; i < this->field_40_size(); i++) {
    total_size += ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_40(i));
  }

  // repeated .Message_1413F6E80
  total_size += 1 * this->field_58_size();
  for (int i = 0; i < this->field_58_size(); i++) {
    total_size += ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_58(i));
  }

  total_size += unknown_fields().size();

  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}
