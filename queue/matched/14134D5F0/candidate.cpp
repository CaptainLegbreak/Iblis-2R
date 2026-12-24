// A protobuf 2.6.1 lite message's Clear(), as protoc writes it (unknown fields kept as a string): three strings,
// three scalars, a repeated message field, the has-bits and the unknown fields.
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message_lite.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/io/coded_stream_ltcg.h"

// Blizzard's string clear, inlined here as the original has it: the text's first byte, then the length.
inline void String_1400357E0::clear() { *pData = 0; nSize = 0; }

class Object_14134D5F0 : public ::google::protobuf::MessageLite
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline bool has_field5() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline ::google::protobuf::string* mutable_unknown_fields() { return &_unknown_fields_; }
    void Clear();
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field1_;                                    // 0x38
    ::google::protobuf::string* field2_;                                    // 0x40
    ::google::protobuf::uint64 field3_;                                     // 0x48
    ::google::protobuf::string* field5_;                                    // 0x50
    ::google::protobuf::uint64 field4_;                                     // 0x58
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::MessageLite> field7_;   // 0x60
    ::google::protobuf::uint32 field6_;                                     // 0x78
};

// 0x000000014134D5F0
void Object_14134D5F0::Clear() {
  if (_has_bits_[0 / 32] & 255) {
    const ::google::protobuf::string* pEmpty = &::google::protobuf::internal::GetEmptyStringAlreadyInited();
    ::memset(&field3_, 0, sizeof(field3_));
    ::memset(&field4_, 0, sizeof(field4_));
    if (has_field1()) {
      if (field1_ != pEmpty) {
        field1_->clear();
      }
    }
    if (has_field2()) {
      if (field2_ != pEmpty) {
        field2_->clear();
      }
    }
    if (has_field5()) {
      if (field5_ != pEmpty) {
        field5_->clear();
      }
    }
    field6_ = 0u;
  }
  field7_.Clear();
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->clear();
}
