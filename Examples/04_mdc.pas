{ Algoritmo de Euclides (maximo divisor comum) }
begin
  read(a);
  read(b);
  while b <> 0 do
  begin
    r := a mod b;
    a := b;
    b := r
  end;
  write('mdc=', a)
end.
