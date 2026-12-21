// A protobuf 2.6 generated message: ByteSize as protoc 2.6.1 writes it (drafted by tools/pbsize.py
// from the class in its parser's unit, 0x140819C20).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_ltcg.h"


// the message whose vtable at slot 0 has 0x0000000140819980 (its deleting destructor)
class Object_140819980 : public ::google::protobuf::Message
{
public:
    inline bool has_field100() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline bool has_field150() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline bool has_field200() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline bool has_field201() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline bool has_field301() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline bool has_field401() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline bool has_field501() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline bool has_field601() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    inline const ::google::protobuf::string& field501() const { return *field501_; }
    inline ::google::protobuf::string* mutable_field501() {
      set_has_field501();
      if (field501_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field501_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field501_;
    }
    inline const ::google::protobuf::string& field601() const { return *field601_; }
    inline ::google::protobuf::string* mutable_field601() {
      set_has_field601();
      if (field601_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field601_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field601_;
    }

    Object_140819980();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x0000000140819C20
    int ByteSize() const;

private:
    inline void set_has_field100() { _has_bits_[0] |= 0x00000001u; }
    inline void set_has_field150() { _has_bits_[0] |= 0x00000002u; }
    inline void set_has_field200() { _has_bits_[0] |= 0x00000004u; }
    inline void set_has_field201() { _has_bits_[0] |= 0x00000008u; }
    inline void set_has_field301() { _has_bits_[0] |= 0x00000010u; }
    inline void set_has_field401() { _has_bits_[0] |= 0x00000020u; }
    inline void set_has_field501() { _has_bits_[0] |= 0x00000040u; }
    inline void set_has_field601() { _has_bits_[0] |= 0x00000080u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    bool field100_;
    bool field150_;
    bool field200_;
    bool field201_;
    bool field301_;
    bool field401_;
    ::google::protobuf::string* field501_;
    ::google::protobuf::string* field601_;
};

// 0x000000014081A4A0
int Object_140819980::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional bool field100 = 100;
    if (has_field100()) {
      total_size += 2 + 1;
    }

    // optional bool field150 = 150;
    if (has_field150()) {
      total_size += 2 + 1;
    }

    // optional bool field200 = 200;
    if (has_field200()) {
      total_size += 2 + 1;
    }

    // optional bool field201 = 201;
    if (has_field201()) {
      total_size += 2 + 1;
    }

    // optional bool field301 = 301;
    if (has_field301()) {
      total_size += 2 + 1;
    }

    // optional bool field401 = 401;
    if (has_field401()) {
      total_size += 2 + 1;
    }

    // optional string field501 = 501;
    if (has_field501()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field501());
    }

    // optional string field601 = 601;
    if (has_field601()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field601());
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
