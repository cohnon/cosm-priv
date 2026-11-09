import @cosm/print_int int -> unit
import @cosm/create (%T0 type) -> ?*%T0
import @cosm/delete (%T0 type, *%T0) -> unit

@add_sub (%lhs int, %rhs int) -> *[2]int
{
	%sum = add (%lhs, %rhs)
	%dif = sub (%lhs, %rhs)
	%res = call @cosm/create [2]int
	%res.0 = get.ref (%res, 0)
	%res.1 = get.ref (%res, 1)
	% = set (%res.0, %lhs)
	% = set (%res.1, %rhs)
	ret %res
}

export @main unit -> unit
{
	%res = call @add_sub (10, 5)
	%res.0 = get (%res, 0)
	%res.1 = get (%res, 1)
	@cosm/print_int %res.0
	@cosm/print_int %res.1
	@cosm/delete %res
	ret %
}
