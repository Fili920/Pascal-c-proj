{ Conjetura de Collatz: numero de passos ate chegar a 1 }
begin
  read(n);
  passos := 0;
  while n <> 1 do
  begin
    if n mod 2 = 0 then n := n div 2 else n := 3 * n + 1;
    passos := passos + 1
  end;
  write('passos=', passos)
end.
