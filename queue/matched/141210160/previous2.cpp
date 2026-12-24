// A protobuf 2.6 generated message: ByteSize as protoc 2.6.1 writes it (drafted by tools/pbsize.py
// from the class in its parser's unit, 0x14120FEF0).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_ltcg.h"

class Message_14117B460 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x000000014117BC20
};
// protobuf's RepeatedPtrFieldBase: the elements, how many are in use, how many exist, the array's size
struct RepeatedPtrField_14121B440
{
    void** ppElements;   // 0x00
    int nSize;           // 0x08
    int nAllocated;      // 0x0C
    int nCapacity;       // 0x10
};
bool sub_000000014121AF40(::google::protobuf::io::CodedInputStream* input, Message_14117B460* value);   // 0x000000014121AF40
struct Message_14121B440;
Message_14121B440* sub_000000014121B440(RepeatedPtrField_14121B440* pField);   // 0x000000014121B440

// the message whose vtable at slot 0 has 0x000000014120FE00 (its deleting destructor)
class Object_14120FE00 : public ::google::protobuf::Message
{
public:
    inline int field2_size() const { return field2_.nSize; }
    inline const Message_14117B460& field2(int index) const {
      return *static_cast<const Message_14117B460*>(field2_.ppElements[index]);
    }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    inline Message_14117B460* add_field2() { return ((Message_14117B460*)sub_000000014121B440(&field2_)); }

    Object_14120FE00();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x000000014120FEF0
    int ByteSize() const;

private:

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    RepeatedPtrField_14121B440 field2_;
};

// 0x0000000141210160
int Object_14120FE00::ByteSize() const {
  int total_size = 0;

  // repeated .Message_14117B460 field2 = 2;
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
