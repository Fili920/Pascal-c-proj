{ read, if/else e if/else encadeados }
begin
  read(a);
  read(b);
  if a > b then m := a else m := b;
  write('max=', m);
  if m > 0 then write(' positivo')
  else if m < 0 then write(' negativo')
  else write(' zero')
end.
