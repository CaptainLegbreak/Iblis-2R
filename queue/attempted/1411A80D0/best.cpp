// A protobuf 2.6 generated message: ByteSize as protoc 2.6.1 writes it (drafted by tools/pbsize.py
// from the class in its parser's unit, 0x1411A7CF0).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_ltcg.h"

class Message_1411A6BD0 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x00000001411A74D0
};
// protobuf's RepeatedPtrFieldBase: the elements, how many are in use, how many exist, the array's size
struct RepeatedPtrField_14015C740
{
    void** ppElements;   // 0x00
    int nSize;           // 0x08
    int nAllocated;      // 0x0C
    int nCapacity;       // 0x10
};
bool sub_00000001411ADED0(::google::protobuf::io::CodedInputStream* input, Message_1411A6BD0* value);   // 0x00000001411ADED0

void* sub_00000001411AE840(RepeatedPtrField_14015C740* pField);   // 0x00000001411AE840
// iblis: differs void and Message_1411A6BD0 are one message: Add() makes what the reader reads
class Message_1411AA2A0 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x00000001411AAA20
};
bool sub_00000001411AD820(::google::protobuf::io::CodedInputStream* input, Message_1411AA2A0* value);   // 0x00000001411AD820
Message_1411AA2A0* sub_00000001411AE770(RepeatedPtrField_14015C740* pField);   // 0x00000001411AE770

// the message whose vtable at slot 0 has 0x00000001411A7B30 (its deleting destructor)
class Object_1411A7B30 : public ::google::protobuf::Message
{
public:
    inline int field1_size() const { return field1_.nSize; }
    inline const Message_1411A6BD0& field1(int index) const {
      return *static_cast<const Message_1411A6BD0*>(field1_.ppElements[index]);
    }
    inline int field2_size() const { return field2_.nSize; }
    inline const Message_1411AA2A0& field2(int index) const {
      return *static_cast<const Message_1411AA2A0*>(field2_.ppElements[index]);
    }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    inline Message_1411A6BD0* add_field1() { return reinterpret_cast<Message_1411A6BD0*>(sub_00000001411AE840(&field1_)); }
    inline Message_1411AA2A0* add_field2() { return sub_00000001411AE770(&field2_); }

    Object_1411A7B30();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x00000001411A7CF0
    int ByteSize() const;

private:

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    RepeatedPtrField_14015C740 field1_;
    RepeatedPtrField_14015C740 field2_;
};

// 0x00000001411A80D0
int Object_1411A7B30::ByteSize() const {
  int total_size = 0;

  // repeated .Message_1411A6BD0 field1 = 1;
  total_size += 1 * this->field1_size();
  for (int i = 0; i < this->field1_size(); i++) {
    total_size +=
      ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
        this->field1(i));
  }

  // repeated .Message_1411AA2A0 field2 = 2;
  total_size += 1 * this->field2_size();
  for (int i = 0; i < this->field2_size(); i++) {
    total_size +=
      ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
        this->field2(i));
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
