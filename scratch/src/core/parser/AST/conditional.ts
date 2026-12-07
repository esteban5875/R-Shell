import { AST_NODE, Actions, Ptr} from "./block.ts"

export class If extends AST_NODE {
    public Parent: Ptr | null;
    public Action: Actions;
    public Condition: Ptr;

    constructor(action: Actions, condition: Ptr, parent: Ptr | null) {
        super();
        this.Parent = parent;
        this.Action = action;
        this.Condition = condition;
    }
}

export class Else extends AST_NODE {
    public Parent: Ptr;
    public Action: Actions;

    constructor(parent: Ptr, action: Actions) {
        super();
        this.Parent = parent;
        this.Action = action;
    }
}