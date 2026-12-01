{ read para variavel declarada e while com bloco }
var
  n, f, i: integer;
begin
  read(n);
  f := 1;
  i := 2;
  while i <= n do
  begin
    f := f * i;
    i := i + 1
  end;
  write(n, '! = ', f)
end.
