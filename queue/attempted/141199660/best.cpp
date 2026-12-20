// A protobuf 2.6 generated message: ByteSize as protoc 2.6.1 writes it (drafted by tools/pbsize.py
// from the class in its parser's unit, 0x1411992D0).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_ltcg.h"

class Message_141198C10;
namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_141198C10>(const Message_141198C10& value);   // 0x0000000141199B20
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
bool sub_0000000141199900(::google::protobuf::io::CodedInputStream* input, Message_141198C10* value);   // 0x0000000141199900
Message_141198C10* sub_000000014111FB90(RepeatedPtrField_14015C740* pField);   // 0x000000014111FB90

enum Object_1411991D0_Field1 {
  Object_1411991D0_Field1_0 = 0,
  Object_1411991D0_Field1_1 = 1,
  Object_1411991D0_Field1_2 = 2,
  Object_1411991D0_Field1_3 = 3
};

inline bool Object_1411991D0_Field1_IsValid(int value) {
  switch(value) {
    case 0:
    case 1:
    case 2:
    case 3:
      return true;
    default:
      return false;
  }
}

// the message whose vtable at slot 0 has 0x00000001411991D0 (its deleting destructor)
class Object_1411991D0 : public ::google::protobuf::Message
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline Object_1411991D0_Field1 field1() const { return field1_; }
    inline int field2_size() const { return field2_.nSize; }
    inline const Message_141198C10& field2(int index) const {
      return *static_cast<const Message_141198C10*>(field2_.ppElements[index]);
    }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    inline void set_field1(Object_1411991D0_Field1 value) {
      assert(Object_1411991D0_Field1_IsValid(value));
      set_has_field1();
      field1_ = value;
    }
    inline Message_141198C10* add_field2() { return sub_000000014111FB90(&field2_); }

    Object_1411991D0();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x00000001411992D0
    int ByteSize() const;

private:
    inline void set_has_field1() { _has_bits_[0] |= 0x00000001u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    RepeatedPtrField_14015C740 field2_;
    Object_1411991D0_Field1 field1_;
};

// 0x0000000141199660
int Object_1411991D0::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional enum Object_1411991D0_Field1 field1 = 1;
    if (has_field1()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::EnumSize(
          this->field1());
    }

  }
  // repeated .Message_141198C10 field2 = 2;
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
