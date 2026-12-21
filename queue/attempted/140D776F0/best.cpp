// A protobuf 2.6 generated message: ByteSize as protoc 2.6.1 writes it (drafted by tools/pbsize.py
// from the class in its parser's unit, 0x140D76510).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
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
class Message_14075A1E0;
namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_14075A1E0>(const Message_14075A1E0& value);   // 0x00000001407254D0
}  // namespace internal
}  // namespace protobuf
}  // namespace google
class Message_140758630;
namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_140758630>(const Message_140758630& value);   // 0x00000001407255D0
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
class Message_140750000 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x00000001407504D0
};
class Message_140756570 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x00000001407569E0
};
class Message_140717040;
namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_140717040>(const Message_140717040& value);   // 0x00000001407185E0
}  // namespace internal
}  // namespace protobuf
}  // namespace google
class Message_140755440;
namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_140755440>(const Message_140755440& value);   // 0x0000000140718670
}  // namespace internal
}  // namespace protobuf
}  // namespace google
class Message_14074A440 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x000000014074B470
};
class Message_140751240 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x00000001407517F0
};
class Message_140757610;
namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_140757610>(const Message_140757610& value);   // 0x00000001407187B0
}  // namespace internal
}  // namespace protobuf
}  // namespace google
class Message_14074D700 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x000000014074EA10
};
class Message_140752480;
namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_140752480>(const Message_140752480& value);   // 0x00000001407189B0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

// the message whose vtable at slot 0 has 0x0000000140D75FF0 (its deleting destructor)
class Object_140D75FF0 : public ::google::protobuf::Message
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline bool has_field3() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const Message_140748F50& field3(const Object_140D75FF0* default_instance) const {
      return field3_ != NULL ? *field3_ : *default_instance->field3_;
    }
    inline bool has_field4() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline const Message_14073D9F0& field4(const Object_140D75FF0* default_instance) const {
      return field4_ != NULL ? *field4_ : *default_instance->field4_;
    }
    inline bool has_field5() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline const Message_14073FB60& field5(const Object_140D75FF0* default_instance) const {
      return field5_ != NULL ? *field5_ : *default_instance->field5_;
    }
    inline bool has_field6() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline const Message_14075A1E0& field6(const Object_140D75FF0* default_instance) const {
      return field6_ != NULL ? *field6_ : *default_instance->field6_;
    }
    inline bool has_field8() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline const Message_140750000& field8(const Object_140D75FF0* default_instance) const {
      return field8_ != NULL ? *field8_ : *default_instance->field8_;
    }
    inline bool has_field9() const { return (_has_bits_[0] & 0x00000100u) != 0; }
    inline const Message_140756570& field9(const Object_140D75FF0* default_instance) const {
      return field9_ != NULL ? *field9_ : *default_instance->field9_;
    }
    inline bool has_field10() const { return (_has_bits_[0] & 0x00000200u) != 0; }
    inline const Message_140717040& field10(const Object_140D75FF0* default_instance) const {
      return field10_ != NULL ? *field10_ : *default_instance->field10_;
    }
    inline bool has_field11() const { return (_has_bits_[0] & 0x00000400u) != 0; }
    inline const Message_140755440& field11(const Object_140D75FF0* default_instance) const {
      return field11_ != NULL ? *field11_ : *default_instance->field11_;
    }
    inline bool has_field12() const { return (_has_bits_[0] & 0x00000800u) != 0; }
    inline const Message_14074A440& field12(const Object_140D75FF0* default_instance) const {
      return field12_ != NULL ? *field12_ : *default_instance->field12_;
    }
    inline bool has_field13() const { return (_has_bits_[0] & 0x00001000u) != 0; }
    inline const Message_140751240& field13(const Object_140D75FF0* default_instance) const {
      return field13_ != NULL ? *field13_ : *default_instance->field13_;
    }
    inline bool has_field14() const { return (_has_bits_[0] & 0x00002000u) != 0; }
    inline const Message_140757610& field14(const Object_140D75FF0* default_instance) const {
      return field14_ != NULL ? *field14_ : *default_instance->field14_;
    }
    inline bool has_field15() const { return (_has_bits_[0] & 0x00004000u) != 0; }
    inline const Message_14074D700& field15(const Object_140D75FF0* default_instance) const {
      return field15_ != NULL ? *field15_ : *default_instance->field15_;
    }
    inline bool has_field16() const { return (_has_bits_[0] & 0x00008000u) != 0; }
    inline const Message_140752480& field16(const Object_140D75FF0* default_instance) const {
      return field16_ != NULL ? *field16_ : *default_instance->field16_;
    }
    inline int field7_size() const { return field7_.nSize; }
    inline const Message_140758630& field7(int index) const {
      return *static_cast<const Message_140758630*>(field7_.ppElements[index]);
    }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Object_140D75FF0* default_instance_;   // 0x0000000141DEB8E0
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    inline const ::google::protobuf::string& field1() const { return *field1_; }
    inline ::google::protobuf::string* mutable_field1() {
      set_has_field1();
      if (field1_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field1_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field1_;
    }
    inline const ::google::protobuf::string& field2() const { return *field2_; }
    inline ::google::protobuf::string* mutable_field2() {
      set_has_field2();
      if (field2_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field2_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field2_;
    }
    Message_140748F50* mutable_field3();   // 0x0000000140747070
    Message_14073D9F0* mutable_field4();   // 0x0000000140747130
    Message_14073FB60* mutable_field5();   // 0x0000000140C826A0
    Message_14075A1E0* mutable_field6();   // 0x0000000140C82710
    Message_140750000* mutable_field8();   // 0x0000000140C827B0
    Message_140756570* MutableChild();   // 0x0000000140C82870
    Message_140717040* mutable_field10();   // 0x0000000140C82930
    Message_140755440* mutable_field11();   // 0x0000000140C829C0
    Message_14074A440* mutable_field12();   // 0x0000000140C82A50
    Message_140751240* mutable_field13();   // 0x0000000140C82AD0
    Message_140757610* mutable_field14();   // 0x0000000140C82B70
    Message_14074D700* mutable_field15();   // 0x0000000140C82C10
    Message_140752480* mutable_field16();   // 0x0000000140C82CE0

    Object_140D75FF0();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x0000000140D76510
    int ByteSize() const;

private:
    inline void set_has_field1() { _has_bits_[0] |= 0x00000001u; }
    inline void set_has_field2() { _has_bits_[0] |= 0x00000002u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field1_;
    ::google::protobuf::string* field2_;
    Message_140748F50* field3_;
    Message_14073D9F0* field4_;
    Message_14073FB60* field5_;
    Message_14075A1E0* field6_;
    RepeatedPtrField_14015C740 field7_;
    Message_140750000* field8_;
    Message_140756570* field9_;
    Message_140717040* field10_;
    Message_140755440* field11_;
    Message_14074A440* field12_;
    Message_140751240* field13_;
    Message_140757610* field14_;
    Message_14074D700* field15_;
    Message_140752480* field16_;
};

// 0x0000000140D776F0
int Object_140D75FF0::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // read once for the group, as the image does (LTCG)
    const Object_140D75FF0* default_instance = default_instance_;
    // optional string field1 = 1;
    if (has_field1()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field1());
    }

    // optional string field2 = 2;
    if (has_field2()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field2());
    }

    // optional .Message_140748F50 field3 = 3;
    if (has_field3()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field3(default_instance));
    }

    // optional .Message_14073D9F0 field4 = 4;
    if (has_field4()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field4(default_instance));
    }

    // optional .Message_14073FB60 field5 = 5;
    if (has_field5()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field5(default_instance));
    }

    // optional .Message_14075A1E0 field6 = 6;
    if (has_field6()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field6(default_instance));
    }

    // optional .Message_140750000 field8 = 8;
    if (has_field8()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field8(default_instance));
    }

  }
  if (_has_bits_[8 / 32] & (0xffu << (8 % 32))) {
    // read once for the group, as the image does (LTCG)
    const Object_140D75FF0* default_instance = default_instance_;
    // optional .Message_140756570 field9 = 9;
    if (has_field9()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field9(default_instance));
    }

    // optional .Message_140717040 field10 = 10;
    if (has_field10()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field10(default_instance));
    }

    // optional .Message_140755440 field11 = 11;
    if (has_field11()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field11(default_instance));
    }

    // optional .Message_14074A440 field12 = 12;
    if (has_field12()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field12(default_instance));
    }

    // optional .Message_140751240 field13 = 13;
    if (has_field13()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field13(default_instance));
    }

    // optional .Message_140757610 field14 = 14;
    if (has_field14()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field14(default_instance));
    }

    // optional .Message_14074D700 field15 = 15;
    if (has_field15()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field15(default_instance));
    }

    // optional .Message_140752480 field16 = 16;
    if (has_field16()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field16(default_instance));
    }

  }
  // repeated .Message_140758630 field7 = 7;
  total_size += 1 * this->field7_size();
  for (int i = 0; i < this->field7_size(); i++) {
    total_size +=
      ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
        this->field7(i));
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
