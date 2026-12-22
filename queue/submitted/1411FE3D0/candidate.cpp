// WireFormatLite::MessageSizeNoVirtual for a protobuf 2.6 generated message, out of line, with its ByteSize inlined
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

class Message_1411A74D0 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x00000001411A74D0
};

class Message_1411AAA20 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x00000001411AAA20
};

class Message_1411FE3D0 : public ::google::protobuf::Message
{
public:
    inline int field_18_size() const { return field_18_.size(); }
    inline const Message_1411A74D0& field_18(int index) const { return field_18_.Get(index); }
    inline int field_30_size() const { return field_30_.size(); }
    inline const Message_1411AAA20& field_30(int index) const { return field_30_.Get(index); }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::RepeatedPtrField< Message_1411A74D0 > field_18_;   // 0x18
    ::google::protobuf::RepeatedPtrField< Message_1411AAA20 > field_30_;   // 0x30
};

__forceinline int Message_1411FE3D0::ByteSize() const {
  int total_size = 0;

  // repeated .Message_1411A74D0
  total_size += 1 * this->field_18_size();
  for (int i = 0; i < this->field_18_size(); i++) {
    total_size += ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_18(i));
  }

  // repeated .Message_1411AAA20
  total_size += 1 * this->field_30_size();
  for (int i = 0; i < this->field_30_size(); i++) {
    total_size += ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_30(i));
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

namespace google {
namespace protobuf {
namespace internal {

template <>
// 0x00000001411FE3D0
int WireFormatLite::MessageSizeNoVirtual<Message_1411FE3D0>(const Message_1411FE3D0& value)
{
  return LengthDelimitedSize(value.Message_1411FE3D0::ByteSize());
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
