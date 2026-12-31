def V(t):
    k=t.rindex('// 0x0000000141283C10'); H,T=t[:k],t[k:]; T=T.replace('* __restrict functions','*functions'); o=[('no r',H+T)]
    a='functions = SLJIT_MALLOC(sizeof(executable_functions), compiler->allocator_data);'; i=T.index(a); e=T.index('  extra->flags |= PCRE_EXTRA_EXECUTABLE_JIT;\n  }',i); B=T[i:e]
    o.append(('local r',H+T[:i]+'executable_functions * __restrict fn;\n  f'+B[1:].replace('functions = SLJIT_MALLOC','fn = SLJIT_MALLOC',1).replace('  if (functions == NULL)','  if (fn == NULL)').replace('memset(functions','memset(fn').replace('functions->','fn->').replace('extra->executable_jit = functions','extra->executable_jit = functions = fn')[0:]+T[e:]) if 0 else ('x',''))
    b=B.replace('functions = SLJIT','fn = SLJIT').replace('if (functions ==','if (fn ==').replace('memset(functions','memset(fn').replace('functions->','fn->')
    o.pop(); 
    o.append(('local r A',H+T[:i]+'executable_functions * __restrict fn;\n  '+b.replace('extra->executable_jit = functions;','extra->executable_jit = fn;\n  functions = fn;')+T[e:]))
    o.append(('local r B',H+T[:i]+'executable_functions * __restrict fn;\n  '+b.replace('extra->executable_jit = functions;','extra->executable_jit = functions = fn;')+T[e:]))
    o.append(('local r C',H+T[:i]+'executable_functions * __restrict fn;\n  '+b.replace('extra->executable_jit = functions;','extra->executable_jit = fn;')+T[e:].replace('  extra->flags |= PCRE_EXTRA_EXECUTABLE_JIT;\n  }','  extra->flags |= PCRE_EXTRA_EXECUTABLE_JIT;\n  functions = fn;\n  }',1)))
    o.append(('local A nr',H+T[:i]+'executable_functions * fn;\n  '+b.replace('extra->executable_jit = functions;','extra->executable_jit = fn;\n  functions = fn;')+T[e:]))
    return o
