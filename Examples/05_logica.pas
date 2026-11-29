{ and, or, not, booleanos como valores e avaliacao em curto-circuito }
begin
  x := 6;
  if (x > 0) and (x < 10) then write('A');
  if (x < 0) or (x = 6) then write('B');
  if not (x = 6) then write('C') else write('D');
  par := x mod 2 = 0;
  grande := x > 100;
  write(' ', par, grande);
  k := 0;
  if (k <> 0) and (x mod k = 0) then write(' E') else write(' F')
end.
