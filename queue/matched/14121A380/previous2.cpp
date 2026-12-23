// A protobuf 2.6 generated message: ByteSize as protoc 2.6.1 writes it (drafted by tools/pbsize.py
// from the class in its parser's unit, 0x141219F60).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_ltcg.h"

class Message_141190A30;
namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_141190A30>(const Message_141190A30& value);   // 0x0000000141191080
}  // namespace internal
}  // namespace protobuf
}  // namespace google
// protobuf's RepeatedPtrFieldBase: the elements, how many are in use, how many exist, the array's size
struct RepeatedPtrField_141191D20
{
    void** ppElements;   // 0x00
    int nSize;           // 0x08
    int nAllocated;      // 0x0C
    int nCapacity;       // 0x10
};
bool sub_0000000141190A30(::google::protobuf::io::CodedInputStream* input, Message_141190A30* value);   // 0x0000000141190A30
struct Message_141191D20;
Message_141191D20* sub_0000000141191D20(RepeatedPtrField_141191D20* pField);   // 0x0000000141191D20
class Message_141178960 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x0000000141179130
};
bool sub_000000014118EC70(::google::protobuf::io::CodedInputStream* input, Message_141178960* value);   // 0x000000014118EC70

// the message whose vtable at slot 0 has 0x0000000141219DB0 (its deleting destructor)
class Object_141219DB0 : public ::google::protobuf::Message
{
public:
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint64 field2() const { return field2_; }
    inline bool has_field3() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const Message_141178960& field3() const {
      return field3_ != NULL ? *field3_ : *default_instance_->field3_;
    }
    inline int field1_size() const { return field1_.nSize; }
    inline const Message_141190A30& field1(int index) const {
      return *static_cast<const Message_141190A30*>(field1_.ppElements[index]);
    }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Object_141219DB0* default_instance_;   // 0x0000000141E0FEF0
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    inline Message_141190A30* add_field1() { return ((Message_141190A30*)sub_0000000141191D20(&field1_)); }
    Message_141178960* mutable_field3();   // 0x000000014120B500

    Object_141219DB0();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x0000000141219F60
    int ByteSize() const;

private:
    inline void set_has_field2() { _has_bits_[0] |= 0x00000002u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    RepeatedPtrField_141191D20 field1_;
    ::google::protobuf::uint64 field2_;
    Message_141178960* field3_;
};

// 0x000000014121A380
int Object_141219DB0::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[1 / 32] & (0xffu << (1 % 32))) {
    // optional uint64 field2 = 2;
    if (has_field2()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field2());
    }

    // optional .Message_141178960 field3 = 3;
    if (has_field3()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field3());
    }

  }
  // repeated .Message_141190A30 field1 = 1;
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
