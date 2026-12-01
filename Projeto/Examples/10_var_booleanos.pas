{ Booleanos declarados: valor inicial 0 (false), not e or }
var
  a, b, c: boolean;
begin
  write('antes=', a);
  a := true;
  b := not a;
  c := a or b;
  write(' depois=', a, b, c)
end.
