{ Primos ate 30: while dentro de while, condicao composta e booleano }
begin
  n := 2;
  while n <= 30 do
  begin
    d := 2;
    primo := true;
    while (d * d <= n) and primo do
    begin
      if n mod d = 0 then primo := false;
      d := d + 1
    end;
    if primo then write(n, ' ');
    n := n + 1
  end
end.
