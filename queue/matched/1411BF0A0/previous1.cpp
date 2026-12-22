// A protobuf 2.6 generated message: ByteSize as protoc 2.6.1 writes it (drafted by tools/pbsize.py
// from the class in its parser's unit, 0x1411BEB30).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_ltcg.h"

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
bool sub_0000000140711F50(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x0000000140711F50

// the message whose vtable at slot 0 has 0x00000001411BE7C0 (its deleting destructor)
class Object_1411BE7C0 : public ::google::protobuf::Message
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_1411C22D0& field1() const {
      return field1_ != NULL ? *field1_ : *default_instance_->field1_;
    }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint32 field2() const { return field2_; }
    inline bool has_field3() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline bool has_field4() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline bool has_field5() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Object_1411BE7C0* default_instance_;   // 0x0000000141E0FB50
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    Message_1411C22D0* mutable_field1();   // 0x0000000140C35800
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
    inline const ::google::protobuf::string& field4() const { return *field4_; }
    inline ::google::protobuf::string* mutable_field4() {
      set_has_field4();
      if (field4_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field4_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field4_;
    }
    inline const ::google::protobuf::string& field5() const { return *field5_; }
    inline ::google::protobuf::string* mutable_field5() {
      set_has_field5();
      if (field5_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field5_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field5_;
    }

    Object_1411BE7C0();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x00000001411BEB30
    int ByteSize() const;

private:
    inline void set_has_field2() { _has_bits_[0] |= 0x00000002u; }
    inline void set_has_field3() { _has_bits_[0] |= 0x00000004u; }
    inline void set_has_field4() { _has_bits_[0] |= 0x00000008u; }
    inline void set_has_field5() { _has_bits_[0] |= 0x00000010u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_1411C22D0* field1_;
    ::google::protobuf::string* field3_;
    ::google::protobuf::string* field4_;
    ::google::protobuf::string* field5_;
    ::google::protobuf::uint32 field2_;
};

// 0x00000001411BF0A0
int Object_1411BE7C0::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional .Message_1411C22D0 field1 = 1;
    if (has_field1()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field1());
    }

    // optional uint32 field2 = 2;
    if (has_field2()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field2());
    }

    // optional string field3 = 3;
    if (has_field3()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field3());
    }

    // optional bytes field4 = 4;
    if (has_field4()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::BytesSize(
          this->field4());
    }

    // optional string field5 = 5;
    if (has_field5()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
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
