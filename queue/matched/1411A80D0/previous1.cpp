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

class Message_1411A80D0 : public ::google::protobuf::Message
{
public:
    inline int field1_size() const { return field1_.size(); }
    inline const Message_1411A74D0& field1(int index) const { return field1_.Get(index); }
    inline int field2_size() const { return field2_.size(); }
    inline const Message_1411AAA20& field2(int index) const { return field2_.Get(index); }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::RepeatedPtrField< Message_1411A74D0 > field1_;   // 0x18
    ::google::protobuf::RepeatedPtrField< Message_1411AAA20 > field2_;   // 0x30
};

// ByteSize of the message with two repeated sub-message fields sized by their out-of-line ByteSize, as protoc 2.6.1 writes it.
// 0x00000001411A80D0
int Message_1411A80D0::ByteSize() const {
  int total_size = 0;

  // repeated .Message_1411A74D0 field1 = 1;
  total_size += 1 * this->field1_size();
  for (int i = 0; i < this->field1_size(); i++) {
    total_size +=
      ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(
        this->field1(i).Message_1411A74D0::ByteSize());
  }

  // repeated .Message_1411AAA20 field2 = 2;
  total_size += 1 * this->field2_size();
  for (int i = 0; i < this->field2_size(); i++) {
    total_size +=
      ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(
        this->field2(i).Message_1411AAA20::ByteSize());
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
