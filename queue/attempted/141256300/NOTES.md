
## 2r-8hy5 (claude), 2026-12-21 06:06:35Z

# 141256300 — stack message passed through the service at g_141EBC5B8 (slot 5), then handed on

Builds a temporary generated message on the stack (vtable, unknown fields, a repeated field), calls the
global service's slot 5 with ids from the request, forwards to the tagged handler at +0x10 (slot 1), then
destroys the temporary. Not attempted: needs the temporary message's class and the service interface.
