// A protobuf 2.6 generated message: ByteSize as protoc 2.6.1 writes it (drafted by tools/pbsize.py
// from the class in its parser's unit, 0x140741BA0).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_ltcg.h"

class Message_140748F50 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x0000000140749520
};
class Message_14073D9F0 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x000000014073DF70
};
class Message_14073FB60 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x00000001407408A0
};

// the message whose vtable at slot 0 has 0x00000001407419A0 (its deleting destructor)
class Object_140D6CCC0_1407419A0 : public ::google::protobuf::Message
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_140748F50& field1(const Object_140D6CCC0_1407419A0* default_instance) const {
      return field1_ != NULL ? *field1_ : *default_instance->field1_;
    }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const Message_14073D9F0& field2(const Object_140D6CCC0_1407419A0* default_instance) const {
      return field2_ != NULL ? *field2_ : *default_instance->field2_;
    }
    inline bool has_field3() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const Message_14073FB60& field3(const Object_140D6CCC0_1407419A0* default_instance) const {
      return field3_ != NULL ? *field3_ : *default_instance->field3_;
    }
    inline bool has_field4() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::uint32 field4() const { return field4_; }
    inline bool has_field5() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline ::google::protobuf::uint32 field5() const { return field5_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Object_140D6CCC0_1407419A0* default_instance_;   // 0x0000000141DEB898
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    Message_140748F50* mutable_field1();   // 0x0000000140718AE0
    Message_14073D9F0* mutable_field2();   // 0x00000001404E56B0
    Message_14073FB60* mutable_field3();   // 0x00000001404E5770

    Object_140D6CCC0_1407419A0();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x0000000140741BA0
    int ByteSize() const;

private:
    inline void set_has_field4() { _has_bits_[0] |= 0x00000008u; }
    inline void set_has_field5() { _has_bits_[0] |= 0x00000010u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_140748F50* field1_;
    Message_14073D9F0* field2_;
    Message_14073FB60* field3_;
    ::google::protobuf::uint32 field4_;
    ::google::protobuf::uint32 field5_;
};

// 0x0000000140D6CCC0
int Object_140D6CCC0_1407419A0::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // read once for the group, as the image does (LTCG)
    const Object_140D6CCC0_1407419A0* default_instance = default_instance_;
    // optional .Message_140748F50 field1 = 1;
    if (has_field1()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field1(default_instance));
    }

    // optional .Message_14073D9F0 field2 = 2;
    if (has_field2()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field2(default_instance));
    }

    // optional .Message_14073FB60 field3 = 3;
    if (has_field3()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field3(default_instance));
    }

    // optional uint32 field4 = 4;
    if (has_field4()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field4());
    }

    // optional uint32 field5 = 5;
    if (has_field5()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field5());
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
