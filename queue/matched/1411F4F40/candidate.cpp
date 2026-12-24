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

class Message_1411F5930 : public ::google::protobuf::Message
{
public:
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_1411F5930>(const Message_1411F5930& value);   // 0x00000001411F5930
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1411F4F40 : public ::google::protobuf::Message
{
public:
    inline int field_18_size() const { return field_18_.size(); }
    inline ::google::protobuf::uint32 field_18(int index) const { return field_18_.Get(index); }
    inline int field_30_size() const { return field_30_.size(); }
    inline const Message_1411F5930& field_30(int index) const { return field_30_.Get(index); }
    inline int field_48_size() const { return field_48_.size(); }
    inline const Message_1411F5930& field_48(int index) const { return field_48_.Get(index); }
    inline int field_60_size() const { return field_60_.size(); }
    inline const Message_1411F5930& field_60(int index) const { return field_60_.Get(index); }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::RepeatedField< ::google::protobuf::uint32 > field_18_;   // 0x18
    mutable int _field_18_cached_byte_size_;   // 0x28
    ::google::protobuf::RepeatedPtrField< Message_1411F5930 > field_30_;   // 0x30
    ::google::protobuf::RepeatedPtrField< Message_1411F5930 > field_48_;   // 0x48
    ::google::protobuf::RepeatedPtrField< Message_1411F5930 > field_60_;   // 0x60
};

__forceinline int Message_1411F4F40::ByteSize() const {
  int total_size = 0;

  // repeated fixed32 [packed = true]
  {
    int data_size = 0;
    data_size = 4 * this->field_18_size();
    if (data_size > 0) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(data_size);
    }
    GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
    _field_18_cached_byte_size_ = data_size;
    GOOGLE_SAFE_CONCURRENT_WRITES_END();
    total_size += data_size;
  }

  // repeated .Message_1411F5930
  total_size += 1 * this->field_30_size();
  for (int i = 0; i < this->field_30_size(); i++) {
    total_size += ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_30(i));
  }

  // repeated .Message_1411F5930
  total_size += 1 * this->field_48_size();
  for (int i = 0; i < this->field_48_size(); i++) {
    total_size += ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_48(i));
  }

  // repeated .Message_1411F5930
  total_size += 1 * this->field_60_size();
  for (int i = 0; i < this->field_60_size(); i++) {
    total_size += ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_60(i));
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
// 0x00000001411F4F40
int WireFormatLite::MessageSizeNoVirtual<Message_1411F4F40>(const Message_1411F4F40& value)
{
  return LengthDelimitedSize(value.Message_1411F4F40::ByteSize());
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
