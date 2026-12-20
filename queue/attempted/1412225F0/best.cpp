// A protobuf 2.6 generated message: ByteSize as protoc 2.6.1 writes it (drafted by tools/pbsize.py
// from the class in its parser's unit, 0x1412221E0).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_ltcg.h"

class Message_14118E940;
namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_14118E940>(const Message_14118E940& value);   // 0x000000014118F2C0
}  // namespace internal
}  // namespace protobuf
}  // namespace google
bool sub_000000014118E940(::google::protobuf::io::CodedInputStream* input, Message_14118E940* value);   // 0x000000014118E940
// protobuf's RepeatedPtrFieldBase: the elements, how many are in use, how many exist, the array's size
struct RepeatedPtrField_14015C740
{
    void** ppElements;   // 0x00
    int nSize;           // 0x08
    int nAllocated;      // 0x0C
    int nCapacity;       // 0x10
};
class Message_1410F4D70;
Message_1410F4D70* sub_00000001410F4D70(RepeatedPtrField_14015C740* pField);   // 0x00000001410F4D70
// iblis: differs Message_1410F4D70 and Message_14118E940 are one message: Add() makes what the reader reads

// the message whose vtable at slot 0 has 0x0000000141222030 (its deleting destructor)
class Object_141222030 : public ::google::protobuf::Message
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_14118E940& field1() const {
      return field1_ != NULL ? *field1_ : *default_instance_->field1_;
    }
    inline bool has_field3() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline ::google::protobuf::uint64 field3() const { return field3_; }
    inline int field2_size() const { return field2_.nSize; }
    inline const Message_14118E940& field2(int index) const {
      return *static_cast<const Message_14118E940*>(field2_.ppElements[index]);
    }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Object_141222030* default_instance_;   // 0x0000000141E0FF70
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    Message_14118E940* mutable_field1();   // 0x00000001410E8580
    inline Message_14118E940* add_field2() { return reinterpret_cast<Message_14118E940*>(sub_00000001410F4D70(&field2_)); }

    Object_141222030();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x00000001412221E0
    int ByteSize() const;

private:
    inline void set_has_field3() { _has_bits_[0] |= 0x00000004u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_14118E940* field1_;
    RepeatedPtrField_14015C740 field2_;
    ::google::protobuf::uint64 field3_;
};

// 0x00000001412225F0
int Object_141222030::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional .Message_14118E940 field1 = 1;
    if (has_field1()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field1());
    }

    // optional uint64 field3 = 3;
    if (has_field3()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field3());
    }

  }
  // repeated .Message_14118E940 field2 = 2;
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
