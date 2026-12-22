// A protobuf 2.6.1 lite message's Clear(), as protoc writes it (unknown fields kept as a string): eight optional strings,
// a repeated string field, the has-bits and the unknown fields.
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message_lite.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/io/coded_stream_ltcg.h"

// Blizzard's string clear, inlined here as the original has it: the text's first byte, then the length.
inline void String_140035890::clear() { *pData = 0; nSize = 0; }

class Object_141512240 : public ::google::protobuf::MessageLite
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline bool has_field3() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline bool has_field4() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline bool has_field5() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline bool has_field6() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline bool has_field7() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline bool has_field8() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline ::google::protobuf::string* mutable_unknown_fields() { return &_unknown_fields_; }
    void Clear();
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field1_;                                    // 0x38
    ::google::protobuf::string* field2_;                                    // 0x40
    ::google::protobuf::string* field3_;                                    // 0x48
    ::google::protobuf::string* field4_;                                    // 0x50
    ::google::protobuf::string* field5_;                                    // 0x58
    ::google::protobuf::string* field6_;                                    // 0x60
    ::google::protobuf::string* field7_;                                    // 0x68
    ::google::protobuf::string* field8_;                                    // 0x70
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::string> field9_;   // 0x78
};

// 0x0000000141512240
void Object_141512240::Clear() {
  if (_has_bits_[0 / 32] & 255) {
    const ::google::protobuf::string* pEmpty = &::google::protobuf::internal::GetEmptyStringAlreadyInited();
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
    if (has_field3()) {
      if (field3_ != pEmpty) {
        field3_->clear();
      }
    }
    if (has_field4()) {
      if (field4_ != pEmpty) {
        field4_->clear();
      }
    }
    if (has_field5()) {
      if (field5_ != pEmpty) {
        field5_->clear();
      }
    }
    if (has_field6()) {
      if (field6_ != pEmpty) {
        field6_->clear();
      }
    }
    if (has_field7()) {
      if (field7_ != pEmpty) {
        field7_->clear();
      }
    }
    if (has_field8()) {
      if (field8_ != pEmpty) {
        field8_->clear();
      }
    }
  }
  field9_.Clear();
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->clear();
}
