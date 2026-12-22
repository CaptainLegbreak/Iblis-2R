// WireFormatLite::MessageSizeNoVirtual for a protobuf 2.6.1 lite message (unknown fields kept as a string), out of
// line, with its ByteSize inlined as protoc writes it: an optional string and a repeated message.
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message_lite.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/wire_format_ltcg.h"

class Item_1413C4940 : public ::google::protobuf::MessageLite
{
public:
    int ByteSize() const;
};

class Message_1413C4BA0 : public ::google::protobuf::MessageLite
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field1() const { return *field1_; }
    inline int field2_size() const { return field2_.size(); }
    inline const Item_1413C4940& field2(int index) const { return field2_.Get(index); }
    inline const ::google::protobuf::string& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field1_;                        // 0x38
    ::google::protobuf::RepeatedPtrField< Item_1413C4940 > field2_;   // 0x40
};

namespace google {
namespace protobuf {
namespace internal {

template <>
int WireFormatLite::MessageSizeNoVirtual<Item_1413C4940>(const Item_1413C4940& value);   // 0x00000001413C4940

}  // namespace internal
}  // namespace protobuf
}  // namespace google

__forceinline int Message_1413C4BA0::ByteSize() const
{
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional string field1 = 1;
    if (has_field1()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field1());
    }

  }
  // repeated .Item_1413C4940 field2 = 2;
  total_size += 1 * this->field2_size();
  for (int i = 0; i < this->field2_size(); i++) {
    total_size +=
      ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
        this->field2(i));
  }

  total_size += unknown_fields().size();

  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}

namespace google {
namespace protobuf {
namespace internal {

template <>
// 0x00000001413C4BA0
int WireFormatLite::MessageSizeNoVirtual<Message_1413C4BA0>(const Message_1413C4BA0& value)
{
  return LengthDelimitedSize(value.Message_1413C4BA0::ByteSize());
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
