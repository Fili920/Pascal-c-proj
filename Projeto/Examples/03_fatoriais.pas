{ while com bloco begin/end }
begin
  n := 1;
  f := 1;
  while n <= 8 do
  begin
    f := f * n;
    write(n, '!=', f, ' ');
    n := n + 1
  end
end.
