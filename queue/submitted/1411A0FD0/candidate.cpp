// A protobuf 2.6 generated message: ByteSize as protoc 2.6.1 writes it (drafted by tools/pbsize.py
// from the class in its parser's unit, 0x1411A0930).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_ltcg.h"

class Message_14119D6C0;
namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_14119D6C0>(const Message_14119D6C0& value);   // 0x00000001411AD2E0
}  // namespace internal
}  // namespace protobuf
}  // namespace google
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
class Message_1411ACEE0;
namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_1411ACEE0>(const Message_1411ACEE0& value);   // 0x00000001411AD3C0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

enum Object_1411A06D0_Field3 {
  Object_1411A06D0_Field3_1 = 1,
  Object_1411A06D0_Field3_3 = 3,
  Object_1411A06D0_Field3_4 = 4
};

inline bool Object_1411A06D0_Field3_IsValid(int value) {
  switch(value) {
    case 1:
    case 3:
    case 4:
      return true;
    default:
      return false;
  }
}

// the message whose vtable at slot 0 has 0x00000001411A06D0 (its deleting destructor)
class Object_1411A06D0 : public ::google::protobuf::Message
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_14119D6C0& field1(const Object_1411A06D0* default_instance) const {
      return field1_ != NULL ? *field1_ : *default_instance->field1_;
    }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline bool has_field3() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline Object_1411A06D0_Field3 field3() const { return field3_; }
    inline bool has_field5() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline const Message_1411ACEE0& field5(const Object_1411A06D0* default_instance) const {
      return field5_ != NULL ? *field5_ : *default_instance->field5_;
    }
    inline int field4_size() const { return field4_.nSize; }
    inline const Message_1411AC9B0& field4(int index) const {
      return *static_cast<const Message_1411AC9B0*>(field4_.ppElements[index]);
    }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Object_1411A06D0* default_instance_;   // 0x0000000141E0FA20
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    Message_14119D6C0* mutable_field1();   // 0x0000000140C60B30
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
    inline void set_field3(Object_1411A06D0_Field3 value) {
      assert(Object_1411A06D0_Field3_IsValid(value));
      set_has_field3();
      field3_ = value;
    }
    Message_1411ACEE0* mutable_field5();   // 0x0000000140C60BF0

    Object_1411A06D0();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x00000001411A0930
    int ByteSize() const;

private:
    inline void set_has_field2() { _has_bits_[0] |= 0x00000002u; }
    inline void set_has_field3() { _has_bits_[0] |= 0x00000004u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_14119D6C0* field1_;
    ::google::protobuf::string* field2_;
    RepeatedPtrField_14015C740 field4_;
    Message_1411ACEE0* field5_;
    Object_1411A06D0_Field3 field3_;
};

// 0x00000001411A0FD0
int Object_1411A06D0::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // read once for the group, as the image does (LTCG)
    const Object_1411A06D0* default_instance = default_instance_;
    // optional .Message_14119D6C0 field1 = 1;
    if (has_field1()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field1(default_instance));
    }

    // optional string field2 = 2;
    if (has_field2()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field2());
    }

    // optional enum Object_1411A06D0_Field3 field3 = 3;
    if (has_field3()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::EnumSize(
          this->field3());
    }

    // optional .Message_1411ACEE0 field5 = 5;
    if (has_field5()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field5(default_instance));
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
