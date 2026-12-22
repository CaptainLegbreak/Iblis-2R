// Ported by tools/clone_port.py from the verified 0x00000001411B1890 (Object_1411B30B0::ByteSize): the same code once relocations are masked.
// A protobuf 2.6 generated message: sub_0000000141259500 as protoc 2.6.1 writes it (drafted by tools/pbsize.py
// from the class in its parser's unit, 0x1411B1700).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_ltcg.h"

class Message_141207290 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x0000000141204E10
};
// protobuf's RepeatedPtrFieldBase: the elements, how many are in use, how many exist, the array's size
struct RepeatedPtrField_14015C740
{
    void** ppElements;   // 0x00
    int nSize;           // 0x08
    int nAllocated;      // 0x0C
    int nCapacity;       // 0x10
};
bool sub_00000001411B4920(::google::protobuf::io::CodedInputStream* input, Message_141207290* value);   // 0x00000001411B4920
Message_141207290* sub_00000001411B4A40(RepeatedPtrField_14015C740* pField);   // 0x00000001411B4A40

// the message whose vtable at slot 0 has 0x00000001411B30B0 (its deleting destructor)
class Object_1411B30B0 : public ::google::protobuf::Message
{
public:
    inline int field1_size() const { return field1_.nSize; }
    inline const Message_141207290& field1(int index) const {
      return *static_cast<const Message_141207290*>(field1_.ppElements[index]);
    }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    inline Message_141207290* add_field1() { return sub_00000001411B4A40(&field1_); }

    Object_1411B30B0();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x00000001411B1700
    int sub_0000000141259500() const;

private:

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    RepeatedPtrField_14015C740 field1_;
};

// 0x0000000141259500
int Object_1411B30B0::sub_0000000141259500() const {
  int total_size = 0;

  // repeated .Message_141207290 field1 = 1;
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
