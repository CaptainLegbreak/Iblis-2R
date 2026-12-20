// A protobuf 2.6 generated message: ByteSize as protoc 2.6.1 writes it (drafted by tools/pbsize.py
// from the class in its parser's unit, 0x141221B70).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_ltcg.h"

class Message_141222EF0;
namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_141222EF0>(const Message_141222EF0& value);   // 0x000000014118F2C0
}  // namespace internal
}  // namespace protobuf
}  // namespace google
// protobuf's RepeatedPtrFieldBase: the elements, how many are in use, how many exist, the array's size
struct RepeatedPtrField_14015C740
{
    void** ppElements;   // 0x00
    int nSize;           // 0x08
    int nAllocated;      // 0x0C
    int nCapacity;       // 0x10
};
bool sub_0000000141222EF0(::google::protobuf::io::CodedInputStream* input, Message_141222EF0* value);   // 0x0000000141222EF0
class Message_1410EE270;
Message_1410EE270* sub_00000001412231B0(RepeatedPtrField_14015C740* pField);   // 0x00000001412231B0
// iblis: differs Message_1410EE270 and Message_141222EF0 are one message: Add() makes what the reader reads

// the message whose vtable at slot 0 has 0x0000000141221A80 (its deleting destructor)
class Object_141221A80 : public ::google::protobuf::Message
{
public:
    inline int field1_size() const { return field1_.nSize; }
    inline const Message_141222EF0& field1(int index) const {
      return *static_cast<const Message_141222EF0*>(field1_.ppElements[index]);
    }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    inline Message_141222EF0* add_field1() { return reinterpret_cast<Message_141222EF0*>(sub_00000001412231B0(&field1_)); }

    Object_141221A80();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x0000000141221B70
    int ByteSize() const;

private:

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    RepeatedPtrField_14015C740 field1_;
};

// 0x0000000141221D70
int Object_141221A80::ByteSize() const {
  int total_size = 0;

  // repeated .Message_141222EF0 field1 = 1;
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
