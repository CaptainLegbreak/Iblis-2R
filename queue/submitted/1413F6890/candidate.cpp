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

class Message_1413F6890 : public ::google::protobuf::MessageLite
{
public:
    inline bool has_field_58() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::int32 field_58() const { return field_58_; }
    inline bool has_field_50() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const ::google::protobuf::string& field_50() const { return *field_50_; }
    inline int field_38_size() const { return field_38_.size(); }
    inline const Message_1413F6E80& field_38(int index) const { return field_38_.Get(index); }
    inline const ::google::protobuf::string& unknown_fields() const { return _unknown_fields_; }
    int ByteSize() const;
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::RepeatedPtrField< Message_1413F6E80 > field_38_;   // 0x38
    ::google::protobuf::string* field_50_;   // 0x50
    ::google::protobuf::int32 field_58_;   // 0x58
};

// 0x00000001413F6890
int Message_1413F6890::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional int32
    if (has_field_58()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field_58());
    }

    // optional string
    if (has_field_50()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_50());
    }

  }
  // repeated .Message_1413F6E80
  total_size += 1 * this->field_38_size();
  for (int i = 0; i < this->field_38_size(); i++) {
    total_size += ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_38(i));
  }

  total_size += unknown_fields().size();

  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}
