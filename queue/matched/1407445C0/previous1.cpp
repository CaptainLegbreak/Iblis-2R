// A protobuf 2.6 generated message: ByteSize as protoc 2.6.1 writes it (drafted by tools/pbsize.py
// from the class in its parser's unit, 0x140743FA0).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_ltcg.h"

class Message_140748F50 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x0000000140749520
};
bool sub_00000001407130C0(::google::protobuf::io::CodedInputStream* input, Message_140748F50* value);   // 0x00000001407130C0
bool sub_000000014071FC60(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::int32* value);   // 0x000000014071FC60

enum Object_140743E00_Field4 {
  Object_140743E00_Field4_0 = 0,
  Object_140743E00_Field4_1 = 1
};

inline bool Object_140743E00_Field4_IsValid(int value) {
  switch(value) {
    case 0:
    case 1:
      return true;
    default:
      return false;
  }
}

// the message whose vtable at slot 0 has 0x0000000140743E00 (its deleting destructor)
class Object_140743E00 : public ::google::protobuf::Message
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_140748F50& field1() const {
      return field1_ != NULL ? *field1_ : *default_instance_->field1_;
    }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::int32 field2() const { return field2_; }
    inline bool has_field3() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline ::google::protobuf::int32 field3() const { return field3_; }
    inline bool has_field4() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline Object_140743E00_Field4 field4() const { return field4_; }
    inline bool has_field5() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline ::google::protobuf::int32 field5() const { return field5_; }
    inline bool has_field6() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline ::google::protobuf::int32 field6() const { return field6_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Object_140743E00* default_instance_;   // 0x0000000141DDCE30
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    Message_140748F50* mutable_field1();   // 0x0000000140718AE0
    inline void set_field4(Object_140743E00_Field4 value) {
      assert(Object_140743E00_Field4_IsValid(value));
      set_has_field4();
      field4_ = value;
    }

    Object_140743E00();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x0000000140743FA0
    int ByteSize() const;

private:
    inline void set_has_field2() { _has_bits_[0] |= 0x00000002u; }
    inline void set_has_field3() { _has_bits_[0] |= 0x00000004u; }
    inline void set_has_field4() { _has_bits_[0] |= 0x00000008u; }
    inline void set_has_field5() { _has_bits_[0] |= 0x00000010u; }
    inline void set_has_field6() { _has_bits_[0] |= 0x00000020u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_140748F50* field1_;
    ::google::protobuf::int32 field2_;
    ::google::protobuf::int32 field3_;
    Object_140743E00_Field4 field4_;
    ::google::protobuf::int32 field5_;
    ::google::protobuf::int32 field6_;
};

// 0x00000001407445C0
int Object_140743E00::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional .Message_140748F50 field1 = 1;
    if (has_field1()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field1());
    }

    // optional int32 field2 = 2;
    if (has_field2()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field2());
    }

    // optional int32 field3 = 3;
    if (has_field3()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field3());
    }

    // optional enum Object_140743E00_Field4 field4 = 4;
    if (has_field4()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::EnumSize(
          this->field4());
    }

    // optional int32 field5 = 5;
    if (has_field5()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field5());
    }

    // optional int32 field6 = 6;
    if (has_field6()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field6());
    }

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
