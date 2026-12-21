// A protobuf 2.6 generated message: ByteSize as protoc 2.6.1 writes it (drafted by tools/pbsize.py
// from the class in its parser's unit, 0x141254360).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_ltcg.h"

class Message_141253550 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x0000000141253910
};
// protobuf's RepeatedPtrFieldBase: the elements, how many are in use, how many exist, the array's size
struct RepeatedPtrField_14015C740
{
    void** ppElements;   // 0x00
    int nSize;           // 0x08
    int nAllocated;      // 0x0C
    int nCapacity;       // 0x10
};
bool sub_0000000141252240(::google::protobuf::io::CodedInputStream* input, Message_141253550* value);   // 0x0000000141252240
Message_141253550* sub_0000000141255E60(RepeatedPtrField_14015C740* pField);   // 0x0000000141255E60
class Message_1411C22D0;
namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_1411C22D0>(const Message_1411C22D0& value);   // 0x00000001411C25D0
}  // namespace internal
}  // namespace protobuf
}  // namespace google
bool sub_00000001411C22D0(::google::protobuf::io::CodedInputStream* input, Message_1411C22D0* value);   // 0x00000001411C22D0

// the message whose vtable at slot 0 has 0x0000000141254180 (its deleting destructor)
class Object_141254180 : public ::google::protobuf::Message
{
public:
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const Message_1411C22D0& field2() const {
      return field2_ != NULL ? *field2_ : *default_instance_->field2_;
    }
    inline bool has_field3() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline int field1_size() const { return field1_.nSize; }
    inline const Message_141253550& field1(int index) const {
      return *static_cast<const Message_141253550*>(field1_.ppElements[index]);
    }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Object_141254180* default_instance_;   // 0x0000000141E10140
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    inline Message_141253550* add_field1() { return sub_0000000141255E60(&field1_); }
    Message_1411C22D0* mutable_field2();   // 0x00000001412524A0

    Object_141254180();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x0000000141254360
    int ByteSize() const;

private:
    inline void set_has_field3() { _has_bits_[0] |= 0x00000004u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    RepeatedPtrField_14015C740 field1_;
    Message_1411C22D0* field2_;
    bool field3_;
};

// 0x00000001412547A0
int Object_141254180::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[1 / 32] & (0xffu << (1 % 32))) {
    // optional .Message_1411C22D0 field2 = 2;
    if (has_field2()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field2());
    }

    // optional bool field3 = 3;
    if (has_field3()) {
      total_size += 1 + 1;
    }

  }
  // repeated .Message_141253550 field1 = 1;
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
