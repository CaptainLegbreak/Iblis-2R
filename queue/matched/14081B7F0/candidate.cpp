// A protobuf 2.6 generated message: ByteSize as protoc 2.6.1 writes it (drafted by tools/pbsize.py
// from the class in its parser's unit, 0x14081B1C0).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_ltcg.h"


// the message whose vtable at slot 0 has 0x000000014081AE50 (its deleting destructor)
class Object_14081AE50 : public ::google::protobuf::Message
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline bool has_field100() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline bool has_field200() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline bool has_field300() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline bool has_field400() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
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
    inline const ::google::protobuf::string& field100() const { return *field100_; }
    inline ::google::protobuf::string* mutable_field100() {
      set_has_field100();
      if (field100_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field100_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field100_;
    }
    inline const ::google::protobuf::string& field300() const { return *field300_; }
    inline ::google::protobuf::string* mutable_field300() {
      set_has_field300();
      if (field300_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field300_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field300_;
    }
    inline const ::google::protobuf::string& field400() const { return *field400_; }
    inline ::google::protobuf::string* mutable_field400() {
      set_has_field400();
      if (field400_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field400_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field400_;
    }

    Object_14081AE50();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x000000014081B1C0
    int ByteSize() const;

private:
    inline void set_has_field1() { _has_bits_[0] |= 0x00000001u; }
    inline void set_has_field100() { _has_bits_[0] |= 0x00000002u; }
    inline void set_has_field200() { _has_bits_[0] |= 0x00000004u; }
    inline void set_has_field300() { _has_bits_[0] |= 0x00000008u; }
    inline void set_has_field400() { _has_bits_[0] |= 0x00000010u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field1_;
    ::google::protobuf::string* field100_;
    ::google::protobuf::string* field300_;
    ::google::protobuf::string* field400_;
    bool field200_;
};

// 0x000000014081B7F0
int Object_14081AE50::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional string field1 = 1;
    if (has_field1()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field1());
    }

    // optional string field100 = 100;
    if (has_field100()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field100());
    }

    // optional bool field200 = 200;
    if (has_field200()) {
      total_size += 2 + 1;
    }

    // optional string field300 = 300;
    if (has_field300()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field300());
    }

    // optional string field400 = 400;
    if (has_field400()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field400());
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
