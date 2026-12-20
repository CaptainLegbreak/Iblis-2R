// google::protobuf::internal::WireFormat as protobuf 2.6.1 declares it (BSD-3-Clause, Google Inc.), reduced to the
// functions generated code calls in this image, with their addresses. The full header needs the descriptor and
// reflection headers, which nothing here uses yet.
#pragma once
#include "google/protobuf/stubs/common.h"
#include "google/protobuf/wire_format_lite.h"

namespace google {
namespace protobuf {
namespace io {
class CodedInputStream;
}
class UnknownFieldSet;

namespace internal {

class LIBPROTOBUF_EXPORT WireFormat {
 public:
  // Skips a field value of the given WireType.  The input should start
  // positioned immediately after the tag.  If unknown_fields is non-NULL,
  // the contents of the field will be added to it.
  static bool SkipField(io::CodedInputStream* input, uint32 tag, UnknownFieldSet* unknown_fields);   // 0x0000000140A6C870

 private:
  GOOGLE_DISALLOW_EVIL_CONSTRUCTORS(WireFormat);
};

}  // namespace internal
}  // namespace protobuf
}  // namespace google
