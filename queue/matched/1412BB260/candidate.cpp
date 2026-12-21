// A protobuf 2.6 generated message: ByteSize as protoc 2.6.1 writes it (drafted by tools/pbsize.py
// from the class in its parser's unit, 0x1412BAED0).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_ltcg.h"

class Message_1411AC9B0;
namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_1411AC9B0>(const Message_1411AC9B0& value);   // 0x00000001411ACCC0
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
class Sub_1411ACEE0_3;

enum Object_1412BAD50_Field2 {
  Object_1412BAD50_Field2_1 = 1,
  Object_1412BAD50_Field2_3 = 3,
  Object_1412BAD50_Field2_4 = 4
};

inline bool Object_1412BAD50_Field2_IsValid(int value) {
  switch(value) {
    case 1:
    case 3:
    case 4:
      return true;
    default:
      return false;
  }
}

// the message whose vtable at slot 0 has 0x00000001412BAD50 (its deleting destructor)
class Object_1412BAD50 : public ::google::protobuf::Message
{
public:
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline Object_1412BAD50_Field2 field2() const { return field2_; }
    inline int field1_size() const { return field1_.nSize; }
    inline const Message_1411AC9B0& field1(int index) const {
      return *static_cast<const Message_1411AC9B0*>(field1_.ppElements[index]);
    }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    inline void set_field2(Object_1412BAD50_Field2 value) {
      assert(Object_1412BAD50_Field2_IsValid(value));
      set_has_field2();
      field2_ = value;
    }

    Object_1412BAD50();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x00000001412BAED0
    int ByteSize() const;

private:
    inline void set_has_field2() { _has_bits_[0] |= 0x00000002u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    RepeatedPtrField_14015C740 field1_;
    Object_1412BAD50_Field2 field2_;
};

// 0x00000001412BB260
int Object_1412BAD50::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[1 / 32] & (0xffu << (1 % 32))) {
    // optional enum Object_1412BAD50_Field2 field2 = 2;
    if (has_field2()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::EnumSize(
          this->field2());
    }

  }
  // repeated .Message_1411AC9B0 field1 = 1;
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
