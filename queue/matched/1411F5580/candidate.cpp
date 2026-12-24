// WireFormatLite::MessageSizeNoVirtual for a protobuf 2.6 generated message, out of line, with its ByteSize (as
// protoc 2.6.1 writes it) inlined.
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_ltcg.h"

class Message_1411A3AB0;

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_1411A3AB0>(const Message_1411A3AB0& value);   // 0x00000001411A3AB0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1411F5580 : public ::google::protobuf::Message
{
public:
    inline int field1_size() const { return field1_.size(); }
    inline const Message_1411A3AB0& field1(int index) const { return field1_.Get(index); }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::RepeatedPtrField< Message_1411A3AB0 > field1_;
};

__forceinline int Message_1411F5580::ByteSize() const
{
  int total_size = 0;

  // repeated .Message_1411A3AB0 field1 = 1;
  total_size += 1 * this->field1_size();
  for (int i = 0; i < this->field1_size(); i++) {
    total_size +=
      ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
        this->field1(i));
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

// WireFormatLite::MessageSizeNoVirtual<Message_1411F5580>: the length-prefixed size.
// 0x00000001411F5580
int sub_00000001411F5580(const Message_1411F5580& value)
{
  return ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(value.Message_1411F5580::ByteSize());
}
