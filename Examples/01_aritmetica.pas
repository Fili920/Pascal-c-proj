{ Aritmetica: precedencia, parenteses, div, mod, / e menos unario }
begin
  a := 17;
  b := 5;
  write('soma=', a + b, ' sub=', a - b, ' mul=', a * b);
  write(' div=', a div b, ' mod=', a mod b, ' real=', a / b);
  write(' prec=', 2 + 3 * 4, ' par=', (2 + 3) * 4, ' neg=', -a + 1)
end.
