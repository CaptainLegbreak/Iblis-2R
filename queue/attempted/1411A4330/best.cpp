// A protobuf 2.6 generated message: ByteSize as protoc 2.6.1 writes it (drafted by tools/pbsize.py
// from the class in its parser's unit, 0x1411A3E10).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_ltcg.h"

class Helper_0000000140C60AA0 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x000000014118E1C0
};
bool sub_000000014118DE90(::google::protobuf::io::CodedInputStream* input, Helper_0000000140C60AA0* value);   // 0x000000014118DE90
class Message_1411AC9B0 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x00000001411ACCC0
};
// protobuf's RepeatedPtrFieldBase: the elements, how many are in use, how many exist, the array's size
struct RepeatedPtrField_14015C740
{
    void** ppElements;   // 0x00
    int nSize;           // 0x08
    int nAllocated;      // 0x0C
    int nCapacity;       // 0x10
};
bool sub_00000001411AC9B0(::google::protobuf::io::CodedInputStream* input, Message_1411AC9B0* value);   // 0x00000001411AC9B0
class Sub_1411ACEE0_3;
Sub_1411ACEE0_3* sub_0000000140C31730(RepeatedPtrField_14015C740* pField);   // 0x0000000140C31730
// iblis: differs Sub_1411ACEE0_3 and Message_1411AC9B0 are one message: Add() makes what the reader reads

// the message whose vtable at slot 0 has 0x00000001411A3BA0 (its deleting destructor)
class Object_1411A3BA0 : public ::google::protobuf::Message
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Helper_0000000140C60AA0& field1() const {
      return field1_ != NULL ? *field1_ : *default_instance_->field1_;
    }
    inline bool has_field3() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline bool has_field5() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::uint64 field5() const { return field5_; }
    inline int field4_size() const { return field4_.nSize; }
    inline const Message_1411AC9B0& field4(int index) const {
      return *static_cast<const Message_1411AC9B0*>(field4_.ppElements[index]);
    }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Object_1411A3BA0* default_instance_;   // 0x0000000141E0F9D0
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    Helper_0000000140C60AA0* mutable_field1();   // 0x0000000140C60AA0
    inline const ::google::protobuf::string& field3() const { return *field3_; }
    inline ::google::protobuf::string* mutable_field3() {
      set_has_field3();
      if (field3_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field3_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field3_;
    }
    inline Message_1411AC9B0* add_field4() { return reinterpret_cast<Message_1411AC9B0*>(sub_0000000140C31730(&field4_)); }

    Object_1411A3BA0();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x00000001411A3E10
    int ByteSize() const;

private:
    inline void set_has_field3() { _has_bits_[0] |= 0x00000002u; }
    inline void set_has_field5() { _has_bits_[0] |= 0x00000008u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Helper_0000000140C60AA0* field1_;
    ::google::protobuf::string* field3_;
    RepeatedPtrField_14015C740 field4_;
    ::google::protobuf::uint64 field5_;
};

// 0x00000001411A4330
int Object_1411A3BA0::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional .Helper_0000000140C60AA0 field1 = 1;
    if (has_field1()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field1());
    }

    // optional string field3 = 3;
    if (has_field3()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field3());
    }

    // optional uint64 field5 = 5;
    if (has_field5()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->field5());
    }

  }
  // repeated .Message_1411AC9B0 field4 = 4;
  total_size += 1 * this->field4_size();
  for (int i = 0; i < this->field4_size(); i++) {
    total_size +=
      ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
        this->field4(i));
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
